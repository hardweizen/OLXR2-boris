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

#define SAMPLE_GRAINS		12			//at once
#define SAMPLE_GRAINS_MAX	16			//and some that fade out for a new hit

//the settings of the FM page. The first one is the role 0, the others are parameters stream has no other use for
//(sampleGrains_setting): part of the kit format. The tail is one of the whole kit, a kit has only one stream
enum GrainSetting
{
	GRAIN_SIZE,			//5 to 500 ms
	GRAIN_DENSITY,		//0.5 to 12 at once
	GRAIN_SPREAD,		//random place
	GRAIN_SPEED,		//of the place, 63: it stays
	GRAIN_PITCH,		//random pitch: up to the middle fine, above it octaves and fifths
	GRAIN_WIDTH,		//random panning
	GRAIN_TAIL,			//how long the cloud of the last hit goes on under the new one, 0: it is cut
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
	uint8_t old;		//1: of an earlier hit, 2: has to make room
	float rest;			//samples it fades out in, 0: it doesn't
	float attack;		//of the first one after a hit or a jump: 1 / the part of its length it fades in. 0: all others
} SampleGrain;

//with a tail two clouds sound at once, the old one louder than the new one after a quiet hit: they come out at a quarter of the level
#define GRAIN_HEADROOM		4.f

enum GrainOpening { GRAIN_OPENING_NO, GRAIN_OPENING_HIT, GRAIN_OPENING_JUMP };

typedef struct
{
	SampleGrain grain[SAMPLE_GRAINS_MAX];
	float wait;			//samples until the next one
	float walked;		//frames from the start of the part
	float place;		//frame of the file
	float oldPlace, oldWait;	//the tail: the cloud of the last hit
	float carry;		//for the next hit: the level at which the old grains go on, 0: they are cut
	float volume;		//of the voice
	float tail, tailStep;		//its level, and how much it falls per block
	uint32_t noise;
	uint8_t opening;	//the next one is the first, at the place (enum GrainOpening)
	uint8_t leaving;	//the place has jumped out of the window: blocks until the old grains are silent
} SampleGrains;

#define PAR_GRAIN_TAIL		PAR_UNUSED_1

struct SampleSourceStruct;
void sampleGrains_init(struct SampleSourceStruct* s);
/** one block, added to left and right (NULL: mono). step: frames of the file per sample at this pitch. */
void sampleGrains_render(struct SampleSourceStruct* s, const uint8_t strike, const float step, float* left, float* right);
/** a parameter of a slot: which setting it is (and whose), NUM_GRAIN_SETTINGS: none */
uint8_t sampleGrains_setting(const uint16_t par, uint8_t* slot);
/** a parameter has changed (0..1): for the slot that has the engine stream */
void sampleGrains_setParameter(const uint16_t par, const float value);
/** 1 if the old grains go on when a hit starts at this frame: there is a tail, and the place is in the window already */
uint8_t sampleGrains_rings(const struct SampleSourceStruct* s, const uint32_t from);
/** ms */
float sampleGrains_tail(const float tail);
/** ms */
float sampleGrains_length(const float size);
/** at once */
float sampleGrains_overlap(const float density);

#endif /* SAMPLEGRAINS_H_ */
