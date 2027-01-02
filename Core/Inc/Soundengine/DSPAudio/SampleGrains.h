/*
 * SampleGrains.h
 *
 * Copyright (C) 2026 OLXR2+boris contributors
 * SPDX-License-Identifier: GPL-3.0-only
 *
 * This file is part of the LXR firmware. It is licensed under the GNU General
 * Public License version 3, with the additional permission and terms in
 * NOTICE.md. See LICENSE and NOTICE.md in the root of the repository.
 *
 * The engine "stream" with "lop" on "grn": up to 12 short pieces (grains) of the file at once, taken from around one place. They come
 * from a window of the file in RAM (SampleWindow, SampleStream.h) that follows the place.
 */
#ifndef SAMPLEGRAINS_H_
#define SAMPLEGRAINS_H_

#include <stdint.h>

#define SAMPLE_GRAINS		12

//the settings of the FM page. The first one is the role 0, the others are parameters stream has no other use for
//(sampleGrains_setting): part of the kit format
enum GrainSetting
{
	GRAIN_SIZE,			//5 to 500 ms
	GRAIN_DENSITY,		//0.5 to 12 at once
	GRAIN_SPREAD,		//random place
	GRAIN_SPEED,		//of the place, 63: it stays
	GRAIN_PITCH,		//random pitch: up to the middle fine, above it octaves and fifths
	GRAIN_WIDTH,		//random panning
	NUM_GRAIN_SETTINGS
};

typedef struct
{
	uint32_t at;		//frame of the file
	float frac;
	float step;			//frames per sample
	float x, dx;		//0..1 of its length
	float left, right;	//level
	uint8_t start;		//first sample in this block
	uint8_t active;
	float attack;		//of the first one after a hit or a jump: 1 / the part of its length it fades in. 0: all others
} SampleGrain;

enum GrainOpening { GRAIN_OPENING_NO, GRAIN_OPENING_HIT, GRAIN_OPENING_JUMP };

typedef struct
{
	SampleGrain grain[SAMPLE_GRAINS];
	float wait;			//samples until the next one
	float walked;		//frames from the start of the part
	uint32_t noise;
	uint8_t opening;	//the next one is the first, at the place (enum GrainOpening)
	uint8_t leaving;	//the place has jumped out of the window: blocks until the old grains are silent
} SampleGrains;

struct SampleSourceStruct;
void sampleGrains_init(struct SampleSourceStruct* s);
/** one block, added to left and right (NULL: mono). step: frames of the file per sample at this pitch */
void sampleGrains_render(struct SampleSourceStruct* s, const uint8_t strike, const float step, float* left, float* right);
/** a parameter of a slot: which setting it is (and whose), NUM_GRAIN_SETTINGS: none */
uint8_t sampleGrains_setting(const uint16_t par, uint8_t* slot);
/** a parameter has changed (0..1): for the slot that has the engine stream */
void sampleGrains_setParameter(const uint16_t par, const float value);
/** ms */
float sampleGrains_length(const float size);
/** at once */
float sampleGrains_overlap(const float density);

#endif /* SAMPLEGRAINS_H_ */
