/*
 * TapeDelay.c: delay with the speed changes and the feedback of a tape machine
 *
 * The time glides, so that turning it bends the pitch of the echoes. The flutter moves it all the time. The loop
 * saturates, and loses highs and the lowest lows each time
 *
 * Copyright (C) 2027 OLXR2+boris contributors
 * SPDX-License-Identifier: GPL-3.0-only
 *
 * This file is part of the LXR firmware. It is licensed under the GNU General
 * Public License version 3, with the additional permission and terms in
 * NOTICE.md. See LICENSE and NOTICE.md in the root of the repository.
 */

#include "Soundengine/DSPAudio/FX/TapeDelay.h"
#include "Soundengine/DSPAudio/FX/FxRamBuffer.h"
#include <math.h>

#define NOINLINE	__attribute__((noinline))
#define TWO_PI		6.28318531f
#define GLIDE		(1.f / 3000.f)
#define MAX_GLIDE	0.9f
#define MIN_TIME	8.f
#define MAX_TIME	(FX_BUFFER_SIZE - 4.f)
#define NUM_WOBBLES	4
//two slow waves and two fast ones that don't meet again soon. Depth in samples: each up to about 1 % of the speed
static const float tape_hz[NUM_WOBBLES] = { 0.43f, 0.71f, 6.3f, 9.7f };
static const float tape_depth[NUM_WOBBLES] = { 160.f, 100.f, 11.f, 6.f };

static struct
{
	float time, timeSet;
	float flutter, flutterSet;
	float saturation, saturationSet;
	float phase[NUM_WOBBLES];
	float moved;				//samples the flutter is away from the time
	float spread;
	float lp, hp, lpRight;
} tape;

NOINLINE void TapeDelay_set(const float samples, const float flutter, const float saturation, const uint8_t start)
{
	tape.saturationSet = saturation < 0.f ? 0.f : saturation > 1.f ? 1.f : saturation;
	tape.timeSet = samples < MIN_TIME ? MIN_TIME : samples > MAX_TIME ? MAX_TIME : samples;
	tape.flutterSet = flutter < 0.f ? 0.f : flutter > 1.f ? 1.f : flutter;
	if(start)
	{
		tape.time = tape.timeSet;
		tape.flutter = tape.flutterSet;
		tape.saturation = tape.saturationSet;
		tape.lp = tape.hp = tape.lpRight = tape.moved = 0.f;
	}
}
//----------------------------------------------------------------------
//x - 4/27 x^3: flat at 1.5, where it reaches 1
static inline float tape_limit(float x)
{
	if(x > 1.5f) x = 1.5f;
	else if(x < -1.5f) x = -1.5f;
	return x - (4.f/27.f)*x*x*x;
}
static inline float tape_read(const uint32_t write, float time)
{
	if(time < 2.f) time = 2.f;
	else if(time > MAX_TIME) time = MAX_TIME;
	const uint32_t whole = (uint32_t)time;
	const float new = (float)FX_BUFFER[(write - whole) & FX_BUFFER_SIZE];
	const float old = (float)FX_BUFFER[(write - whole - 1) & FX_BUFFER_SIZE];
	return new + (old - new) * (time - whole);
}
//----------------------------------------------------------------------
NOINLINE void TapeDelay_process(const int16_t* restrict in, int32_t* restrict out, const uint32_t size, const uint8_t channels,
		uint32_t write, const float feedback, const float spread)
{
	tape.flutter += (tape.flutterSet - tape.flutter) * 0.05f;
	tape.saturation += (tape.saturationSet - tape.saturation) * 0.05f;
	//louder into the limit (up to 18 dB) and back, and a little duller
	const float drive = 1.f + 7.f * tape.saturation * tape.saturation, undrive = 1.f / drive;
	//(the limit takes level)
	const float level = 32767.f * (1.f + 1.2f * tape.saturation * tape.saturation);
	const float tone = 0.6f - 0.2f * tape.saturation;
	float moved = 0.f;
	for(uint32_t i=0;i<NUM_WOBBLES;i++)
	{
		tape.phase[i] += tape_hz[i] * size * (TWO_PI / REAL_FS);
		if(tape.phase[i] > TWO_PI) tape.phase[i] -= TWO_PI;
		moved += tape_depth[i] * sinf(tape.phase[i]);
	}
	//(the first half of the knob is for slight ones)
	moved *= tape.flutter * tape.flutter;
	//a short time has no room for it
	const float room = tape.time * 0.5f;
	if(moved > room) moved = room;
	else if(moved < -room) moved = -room;
	const float step = (moved - tape.moved) / size;
	tape.spread += (spread - tape.spread) * 0.05f;
	if(spread == 0.f && tape.spread < 0.001f) tape.spread = 0.f;
	const uint8_t wide = channels == 2 && tape.spread != 0.f;
	const float second = 1.f + 0.5f * tape.spread;

	float time = tape.time, offset = tape.moved, lp = tape.lp, hp = tape.hp, lpRight = tape.lpRight;
	const float timeSet = tape.timeSet;
	for(uint32_t i=0;i<size;i++)
	{
		float glide = (timeSet - time) * GLIDE;
		if(glide > MAX_GLIDE) glide = MAX_GLIDE;
		else if(glide < -MAX_GLIDE) glide = -MAX_GLIDE;
		time += glide;
		offset += step;
		const float head = time + offset;
		lp += (tape_read(write, head) - lp) * tone;
		hp += (lp - hp) * 0.004f;
		const float x = lp - hp;
		const int32_t wet = (int32_t)(x * level);
		out[0] += wet;
		if(wide)
		{
			lpRight += (tape_read(write, head * second) - hp - lpRight) * tone;
			out[1] += (int32_t)(lpRight * level);
		}
		else if(channels == 2)
			out[1] += wet;
		out += 2;
		FX_BUFFER[write & FX_BUFFER_SIZE] = (__fp16)(tape_limit(((in[0] + in[1]) * (1.f/32768.f) + x * feedback) * drive) * undrive);
		in += 2;
		write++;
	}
	if(!wide) lpRight = lp - hp;
	tape.time = time; tape.moved = offset; tape.lp = lp; tape.hp = hp; tape.lpRight = lpRight;
}
