/*
 * MasterTape.c
 *
 * SPDX-License-Identifier: GPL-3.0-only
 *
 * This file is part of OpenElixir-02, based on the LXR firmware. It is
 * licensed under the GNU General Public License version 3, with the
 * additional permission and terms in NOTICE.md. See LICENSE and NOTICE.md in
 * the root of the repository.
 */
#include "Soundengine/DSPAudio/MasterTape.h"
#include "Soundengine/DSPAudio/MasterFx.h"
#include "Soundengine/config.h"
#include "stm32f7xx.h"
#include <math.h>
#include <string.h>

//the knobs are followed by at most this much per block (1.45 ms): all the way in 46 ms
#define KNOB_STEP		4.f
#define FULL_SCALE		32768.f
//highs are raised in front of the curve and lowered behind it, so they saturate earlier
#define EMPHASIS_COEF	0.35f		//one pole, about 3 kHz
#define EMPHASIS		0.8f
//resonance of the playback head, a broad band around 80 Hz
#define BUMP_G			0.0057f		//tan(pi * 80 / REAL_FS)
#define BUMP_K			1.25f

typedef struct
{
	float in, out;					//saturation: low-passes of the emphasis
	float high1, high2;				//loss: the two poles for the highs
	float bump1, bump2;				//the head's resonance
} TapeChannel;

typedef struct
{
	float gain, makeup, wet;		//interpolated over the block
	float dead, tone;
} TapeSat;
typedef struct
{
	float coef, bump;				//interpolated over the block
} TapeLoss;

static TapeChannel tape_channel[4];	//both stereo outputs
static float tape_knob[4];			//smoothed: saturation, drive, bias, loss
static TapeSat tape_satNow;
static TapeLoss tape_lossNow = { 1.f, 0.f };

/* The curve is x*(27+x^2)/(27+9*x^2), close to tanh. Too little bias (dead > 0): quiet signals don't get onto
 * the tape, x^2/(x^2+dead). Too much (tone > 0) erases highs, too little leaves more of them. */
__attribute__((noinline)) static void tape_sat(int32_t* x, TapeChannel* c, const TapeSat* from, const TapeSat* to)
{
	const float scale = 1.f / OUTPUT_DMA_SIZE;
	const float gainStep = (to->gain - from->gain) * scale;
	const float makeupStep = (to->makeup - from->makeup) * scale;
	const float wetStep = (to->wet - from->wet) * scale;
	const float dead = to->dead, tone = to->tone;
	const float undo = 1.f / (1.f + EMPHASIS * (1.f - EMPHASIS_COEF));
	float gain = from->gain, makeup = from->makeup, wet = from->wet;
	float in = c->in, out = c->out;
	for(uint32_t i=0;i<OUTPUT_DMA_SIZE;i++)
	{
		gain += gainStep;
		makeup += makeupStep;
		wet += wetStep;
		const float dry = (float)x[2*i];
		in += EMPHASIS_COEF * (dry - in);
		float u = gain * (dry + EMPHASIS * (dry - in));
		u = u > 3.f ? 3.f : u < -3.f ? -3.f : u;		//the curve reaches +-1 there
		const float q = u * u;
		const float y = u * (27.f + q) * q / ((27.f + 9.f*q) * (q + dead));
		const float w = (y + EMPHASIS * (1.f - EMPHASIS_COEF) * out) * undo;
		out += EMPHASIS_COEF * (w - out);
		x[2*i] = (int32_t)(dry + wet * ((w - tone * (w - out)) * makeup - dry));
	}
	c->in = in;
	c->out = out;
}
//----------------------------------------------------------------------
__attribute__((noinline)) static void tape_loss(int32_t* x, TapeChannel* c, const TapeLoss* from, const TapeLoss* to)
{
	const float a1 = 1.f / (1.f + BUMP_G * (BUMP_G + BUMP_K)), a2 = BUMP_G * a1, a3 = BUMP_G * a2;
	const float coefStep = (to->coef - from->coef) * (1.f / OUTPUT_DMA_SIZE);
	const float bumpStep = (to->bump - from->bump) * (1.f / OUTPUT_DMA_SIZE);
	float coef = from->coef, bump = from->bump;
	float high1 = c->high1, high2 = c->high2, ic1 = c->bump1, ic2 = c->bump2;
	for(uint32_t i=0;i<OUTPUT_DMA_SIZE;i++)
	{
		coef += coefStep;
		bump += bumpStep;
		const float v0 = (float)x[2*i];
		const float v3 = v0 - ic2;
		const float v1 = a1*ic1 + a2*v3;
		const float v2 = ic2 + a2*ic1 + a3*v3;
		ic1 = 2.f*v1 - ic1;
		ic2 = 2.f*v2 - ic2;
		//a little less of everything, so that the bass doesn't make it louder
		high1 += coef * ((1.f - 0.3f*bump)*v0 + bump*v1 - high1);
		high2 += coef * (high1 - high2);
		x[2*i] = (int32_t)high2;
	}
	c->high1 = high1;
	c->high2 = high2;
	c->bump1 = ic1;
	c->bump2 = ic2;
}
//----------------------------------------------------------------------
static void tape_calcSat(TapeSat* s)
{
	const float drive = tape_knob[1] * (1.f / 127.f);
	const float bias = (tape_knob[2] - TAPE_BIAS_NORMAL) * (1.f / 64.f);
	const float dB = -7.5f + 23.5f * drive;
	const float gain = powf(10.f, dB * 0.05f);
	const float low = bias < 0.f ? -bias * bias * bias : 0.f;
	s->gain = gain * (1.f / FULL_SCALE);
	//evens out the loudness: what the curve and the dead zone take away
	s->makeup = FULL_SCALE * powf(10.f, (3.6f * drive * drive * drive - dB) * 0.05f) * (1.f + low);
	s->wet = tape_knob[0] * (1.f / 127.f);
	s->dead = 1.e-9f + 0.1f * low * gain;	//never 0: 0/0
	s->tone = (bias < 0.f ? 0.4f : 0.65f) * bias;
}
static void tape_calcLoss(TapeLoss* l)
{
	const float x = tape_knob[3] * (1.f / 127.f);
	l->coef = x == 0.f ? 1.f : 1.f - expf(-6.2831853f / REAL_FS * 26000.f * powf(3800.f / 26000.f, x));
	l->bump = 0.65f * x;
}
//an output that nothing is routed to, and nothing rings on
static uint8_t tape_isAsleep(const int32_t* mix, TapeChannel* c)
{
	for(uint32_t i=0;i<OUTPUT_DMA_SIZE*2;i+=4)
	{
		if(mix[i] | mix[i+1] | mix[i+2] | mix[i+3])
			return 0;
	}
	for(uint8_t ch=0;ch<2;ch++)
	{
		if(fabsf(c[ch].high2) > 0.5f || fabsf(c[ch].high1) > 0.5f || fabsf(c[ch].bump1) > 0.5f || fabsf(c[ch].bump2) > 0.5f ||
				fabsf(c[ch].in) > 0.5f || fabsf(c[ch].out) * tape_satNow.makeup > 0.5f)
			return 0;
	}
	memset(c, 0, 2*sizeof(*c));
	return 1;
}
//----------------------------------------------------------------------
void masterTape_process(int32_t* mix, int32_t* mix2)
{
	const uint8_t wasSat = tape_knob[0] != 0.f, wasLoss = tape_knob[3] != 0.f;
	const uint8_t isSat = wasSat || masterFx_value[MFX_TAPE_SAT] != 0;
	const uint8_t isLoss = wasLoss || masterFx_value[MFX_TAPE_LOSS] != 0;
	if(!isSat && !isLoss)
		return;

	const TapeSat satFrom = tape_satNow;
	const TapeLoss lossFrom = tape_lossNow;
	uint8_t moved = 0;
	for(uint8_t i=0;i<4;i++)
	{
		const float target = masterFx_value[MFX_TAPE_SAT + i], old = tape_knob[i];
		//off: drive and bias are where they belong when the saturation comes in
		const uint8_t jump = (i == 1 || i == 2) && !wasSat;
		tape_knob[i] = jump ? target : target > old + KNOB_STEP ? old + KNOB_STEP : target < old - KNOB_STEP ? old - KNOB_STEP : target;
		if(tape_knob[i] != old)
			moved |= 1 << i;
	}
	if(isSat && (moved & 7 || !wasSat))
		tape_calcSat(&tape_satNow);
	if(moved & 8)
		tape_calcLoss(&tape_lossNow);

	int32_t* const out[2] = { mix, mix2 };
	for(uint8_t o=0;o<2;o++)
	{
		TapeChannel* const c = &tape_channel[2*o];
		if(tape_isAsleep(out[o], c))
			continue;
		for(uint8_t ch=0;ch<2;ch++)
		{
			int32_t* const x = out[o] + ch;
			if(isSat)
			{
				if(!wasSat)
				{
					//starts as if the signal had stood still at its present value
					c[ch].in = (float)x[0];
					c[ch].out = (float)x[0] * tape_satNow.gain;
				}
				tape_sat(x, &c[ch], wasSat ? &satFrom : &(TapeSat){ tape_satNow.gain, tape_satNow.makeup, 0.f, 0.f, 0.f }, &tape_satNow);
			}
			if(isLoss)
			{
				if(!wasLoss)
				{
					c[ch].high1 = c[ch].high2 = (float)x[0];
					c[ch].bump1 = 0.f;
					c[ch].bump2 = (float)x[0];
				}
				tape_loss(x, &c[ch], &lossFrom, &tape_lossNow);
			}
		}
	}
	//off now: nothing of it may keep an output awake
	if(tape_knob[0] == 0.f)
		for(uint8_t ch=0;ch<4;ch++) tape_channel[ch].in = tape_channel[ch].out = 0.f;
	if(tape_knob[3] == 0.f)
		for(uint8_t ch=0;ch<4;ch++) tape_channel[ch].high1 = tape_channel[ch].high2 = tape_channel[ch].bump1 = tape_channel[ch].bump2 = 0.f;
}
