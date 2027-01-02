/*
 * Spiral.c: delay with a frequency shifter in its feedback loop
 *
 * Every echo is a fixed number of Hz higher or lower than the one before. The shifter is a single-sideband modulator:
 * two all-pass chains, 90 degrees apart, times a sine and a cosine
 *
 * Copyright (C) 2027 OLXR2+boris contributors
 * SPDX-License-Identifier: GPL-3.0-only
 *
 * This file is part of the LXR firmware. It is licensed under the GNU General
 * Public License version 3, with the additional permission and terms in
 * NOTICE.md. See LICENSE and NOTICE.md in the root of the repository.
 */

#include "Soundengine/DSPAudio/FX/Spiral.h"
#include "Soundengine/DSPAudio/FX/FxRamBuffer.h"
#include <math.h>
#include <string.h>

//the shift: 1 - 28 in even steps (each a quarter more) from 0.05 to 30 Hz, from 29 (C1) on the notes up to A#6
#define MIN_SHIFT	0.05f			//Hz
#define SLOW_OCTAVES	9.22881869f	//log2(30 / 0.05)
#define NOTE_A4		(SPIRAL_FIRST_NOTE + 45.f)
#define MIN_TIME	(REAL_FS * 0.001f)
#define MAX_TIME	(FX_BUFFER_SIZE - 4.f)
//the time moves like a tape head, at most this far per sample
#define GLIDE		(1.f / 3000.f)
#define MAX_GLIDE	0.9f
#define TWO_PI		6.28318531f
//own design (least squares): 90 degrees between both chains from 25 Hz to half the sample rate - 25 Hz, the other
//sideband is below -44 dB
static const float spiral_coef[2][4] = {
	{ 0.151502917f, 0.711975985f, 0.937113361f, 0.988627365f },
	{ 0.457380179f, 0.861905641f, 0.972313772f, 0.996935423f } };

//(noinline: the callers are in the ITCM, which is nearly full)
#define NOINLINE	__attribute__((noinline))

NOINLINE void Spiral_init(Spiral* d)
{
	memset(d, 0, sizeof(*d));
	d->cosine = 1.f;
	d->time = d->timeSet = REAL_FS * 0.25f;
	d->side = d->sideSet = 1.f;
}
//----------------------------------------------------------------------
NOINLINE void Spiral_start(Spiral* d)
{
	memset(FX_BUFFER, 0, sizeof(__fp16) * (FX_BUFFER_SIZE + 1));
	memset(d->ap, 0, sizeof(d->ap));
	d->lastQ = d->lp = d->hp = 0.f;
	d->time = d->timeSet;
	d->hz = d->hzSet;
	d->side = d->sideSet;
}
//----------------------------------------------------------------------
NOINLINE float Spiral_shiftOf(const float x)
{
	const float last = SPIRAL_FIRST_NOTE - 1.f;
	float v = x * 127.f;
	if(v > SPIRAL_MAX_SHIFT) v = SPIRAL_MAX_SHIFT;
	if(v <= 1.f)
		return v > 0.f ? MIN_SHIFT * v : 0.f;
	const float slow = MIN_SHIFT * powf(2.f, (v < last ? v - 1.f : last - 1.f) * (SLOW_OCTAVES / (last - 1.f)));
	if(v <= last)
		return slow;
	if(v >= SPIRAL_FIRST_NOTE)
		return 440.f * powf(2.f, (v - NOTE_A4) * (1.f/12.f));
	//(only an LFO gets between them)
	return slow + (440.f * powf(2.f, -45.f/12.f) - slow) * (v - last);
}
//----------------------------------------------------------------------
NOINLINE uint8_t Spiral_valueOfShift(const float hz)
{
	uint8_t v = 0;
	//the middle between two values: of the notes the geometric one, which is as good for the others
	while(v < SPIRAL_MAX_SHIFT && hz * hz > Spiral_shiftOf(v / 127.f) * Spiral_shiftOf((v + 1) / 127.f))
		v++;
	return v;
}
//----------------------------------------------------------------------
NOINLINE uint8_t Spiral_valueOfTime(const float samples)
{
	const float v = 127.f * logf(samples / MIN_TIME) / logf(MAX_TIME / MIN_TIME);
	return v <= 0.f ? 0 : v >= 127.f ? 127 : (uint8_t)(v + 0.5f);
}
//----------------------------------------------------------------------
NOINLINE float Spiral_timeOf(const float x)
{
	return MIN_TIME * powf(MAX_TIME / MIN_TIME, x);
}
//----------------------------------------------------------------------
NOINLINE void Spiral_setTime(Spiral* d, const float samples)
{
	d->timeSet = samples < MIN_TIME ? MIN_TIME : samples > MAX_TIME ? MAX_TIME : samples;
}
//----------------------------------------------------------------------
//(an LFO can leave the range)
static float spiral_unit(const float x)
{
	return x > 0.f ? (x < 1.f ? x : 1.f) : 0.f;
}
NOINLINE void Spiral_set(Spiral* d, const float time, const float shift, const float side, const float feedback)
{
	Spiral_setTime(d, Spiral_timeOf(spiral_unit(time)));
	d->hzSet = Spiral_shiftOf(spiral_unit(shift));
	//63 of 127 is the middle
	const float s = spiral_unit(side) * (127.f / 63.f) - 1.f;
	d->sideSet = s > 1.f ? 1.f : s;
	d->feedback = spiral_unit(feedback) * SPIRAL_MAX_FEEDBACK;
}
//----------------------------------------------------------------------
//(z^-2 - c) / (1 - c z^-2)
static inline float spiral_allpass(float* s, const float c, const float x)
{
	const float y = s[1] + c * (s[3] - x);
	s[1] = s[0]; s[0] = x;
	s[3] = s[2]; s[2] = y;
	return y;
}
//x - 4/27 x^3: flat at 1.5, where it reaches 1
static inline float spiral_limit(float x)
{
	if(x > 1.5f) x = 1.5f;
	else if(x < -1.5f) x = -1.5f;
	return x - (4.f/27.f)*x*x*x;
}
//----------------------------------------------------------------------
NOINLINE void Spiral_process(Spiral* restrict d, const int16_t* restrict in, int32_t* restrict out, const uint32_t size, const uint8_t channels)
{
	d->hz += (d->hzSet - d->hz) * 0.1f;
	//the right side: the oscillator is up to a quarter of a turn ahead. The echoes have the same pitch there, but a slow
	//shift gets to the same point at another time
	d->spread += (d->spreadSet - d->spread) * 0.1f;
	if(d->spreadSet == 0.f && d->spread < 0.001f) d->spread = 0.f;
	const uint8_t wide = channels == 2 && d->spread != 0.f;
	const float cr = wide ? cosf(d->spread * (TWO_PI / 4.f)) : 1.f, sr = wide ? sinf(d->spread * (TWO_PI / 4.f)) : 0.f;
	const float w = d->hz * (TWO_PI / REAL_FS);
	const float cw = cosf(w), sw = sinf(w);
	float c = d->cosine, s = d->sine;
	float time = d->time, lp = d->lp, hp = d->hp, lastQ = d->lastQ;
	float side = d->side;
	const float sideStep = (d->sideSet - side) * (0.2f / size);
	const float feedback = d->feedback, timeSet = d->timeSet;
	uint32_t write = d->write;
	for(uint32_t i=0;i<size;i++)
	{
		float glide = (timeSet - time) * GLIDE;
		if(glide > MAX_GLIDE) glide = MAX_GLIDE;
		else if(glide < -MAX_GLIDE) glide = -MAX_GLIDE;
		time += glide;
		const uint32_t whole = (uint32_t)time;
		const float new = (float)FX_BUFFER[(write - whole) & FX_BUFFER_SIZE];
		const float old = (float)FX_BUFFER[(write - whole - 1) & FX_BUFFER_SIZE];
		float x = new + (old - new) * (time - whole);

		//a little darker and without the lowest lows each time
		lp += (x - lp) * 0.75f;
		hp += (lp - hp) * 0.004f;
		x = lp - hp;

		float a = x, b = x;
		for(uint32_t k=0;k<4;k++) a = spiral_allpass(d->ap[0][k], spiral_coef[0][k], a);
		for(uint32_t k=0;k<4;k++) b = spiral_allpass(d->ap[1][k], spiral_coef[1][k], b);
		const float q = lastQ;		//the second chain is a sample later
		lastQ = b;
		const float next = c*cw - s*sw;
		s = s*cw + c*sw;
		c = next;
		side += sideStep;
		x = a*c - side*q*s;
		const float right = wide ? a*(c*cr - s*sr) - side*q*(s*cr + c*sr) : x;

		FX_BUFFER[write] = (__fp16)spiral_limit((in[0] + in[1]) * (1.f/32768.f) + x * feedback);
		in += 2;
		write = (write + 1) & FX_BUFFER_SIZE;

		const int32_t wet = (int32_t)(spiral_limit(x) * 32767.f);
		out[0] += wet;
		if(channels == 2) out[1] += wide ? (int32_t)(spiral_limit(right) * 32767.f) : wet;
		out += 2;
	}
	//the oscillator stays at length 1
	const float fix = 1.5f - 0.5f * (c*c + s*s);
	d->cosine = c * fix;
	d->sine = s * fix;
	d->time = time; d->lp = lp; d->hp = hp; d->lastQ = lastQ;
	d->side = side;
	d->write = write;
}
