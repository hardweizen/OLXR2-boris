/*
 * Spiral.h: delay with a frequency shifter in its feedback loop
 *
 * Copyright (C) 2027 OLXR2+boris contributors
 * SPDX-License-Identifier: GPL-3.0-only
 *
 * This file is part of the LXR firmware. It is licensed under the GNU General
 * Public License version 3, with the additional permission and terms in
 * NOTICE.md. See LICENSE and NOTICE.md in the root of the repository.
 */

#ifndef SPIRAL_H_
#define SPIRAL_H_

#include <stdint.h>

//settings 0 - 1
#define SPIRAL_MAX_SHIFT	2000.f	//Hz
#define SPIRAL_MAX_FEEDBACK	1.1f

typedef struct
{
	float ap[2][4][4];		//the two all-pass chains: x1 x2 y1 y2 of each stage
	float lastQ;
	float sine, cosine;		//oscillator of the shift
	float hz, hzSet;
	float time, timeSet;	//samples
	float side, sideSet;	//-1 down, 0 both, 1 up
	float feedback;
	float lp, hp;
	uint32_t write;
} Spiral;

void Spiral_init(Spiral* d);
/** empties the echoes (FX_BUFFER, shared with the delay) and starts at the set time */
void Spiral_start(Spiral* d);
/** the values of the settings */
float Spiral_shiftOf(float x);		//Hz
float Spiral_timeOf(float x);		//samples
void Spiral_set(Spiral* d, float time, float shift, float side, float feedback);
/** time in samples, instead of the setting */
void Spiral_setTime(Spiral* d, float samples);
/** adds the echoes, without the dry signal, to out (channels 1: only the left one). in: stereo */
void Spiral_process(Spiral* d, const int16_t* in, int32_t* out, uint32_t size, uint8_t channels);

#endif /* SPIRAL_H_ */
