/*
 * SampleSource.h
 *
 * Copyright (C) 2026 OLXR2+boris contributors
 * SPDX-License-Identifier: GPL-3.0-only
 *
 * This file is part of the LXR firmware. It is licensed under the GNU General
 * Public License version 3, with the additional permission and terms in
 * NOTICE.md. See LICENSE and NOTICE.md in the root of the repository.
 *
 * Sound source of the engine "stream": plays a WAV file from the card, see SampleStream.h.
 */
#ifndef SAMPLESOURCE_H_
#define SAMPLESOURCE_H_

#include <stdint.h>
#include "Soundengine/SampleStream.h"
#include "Soundengine/DSPAudio/SampleGrains.h"

enum SampleLoop { SAMPLE_LOOP_OFF, SAMPLE_LOOP_ON, SAMPLE_LOOP_GRAINS, SAMPLE_LOOP_SLICES8, SAMPLE_LOOP_SLICES16, NUM_SAMPLE_LOOPS };
enum SampleTrigger { SAMPLE_TRIGGER_NEW, SAMPLE_TRIGGER_RUN, NUM_SAMPLE_TRIGGERS };

//role parameters (slot_rolePar): part of the kit format
#define SAMPLE_ROLE_SIZE	0		//of the grains, see enum GrainSetting for the others
#define SAMPLE_ROLE_NUMBER	1
#define SAMPLE_ROLE_LOOP	2
#define SAMPLE_ROLE_TRIGGER	3
#define SAMPLE_ROLE_START	4
#define SAMPLE_ROLE_LENGTH	5
#define SAMPLE_ROLE_FOLDER	6		//set with the file (streamBrowser.c)

#define NUM_SAMPLE_LENGTHS	8		//0: to the end of the file, else 2^(value-1) steps

#define SAMPLE_NONE			0xff

typedef struct SampleSourceStruct
{
	volatile uint8_t number;	//settings
	volatile uint8_t folder;
	volatile uint8_t run;		//enum SampleTrigger
	volatile uint8_t loop;		//enum SampleLoop
	volatile uint8_t length;
	volatile __fp16 grain[NUM_GRAIN_SETTINGS];	//0..1
	volatile float start;		//0..1 of the file
	volatile float wantedStart;	//of the last hit
	volatile uint8_t wanted;	//the file of the last hit
	volatile uint8_t loaded;	//the file head and sampleStream belong to, SAMPLE_NONE
	volatile uint8_t failed;	//this one can't be played, SAMPLE_NONE
	volatile uint8_t playing;
	volatile uint8_t waiting;	//hit, but the file isn't there yet: blocks until it is given up
	volatile uint8_t stop;		//fade out
	volatile uint8_t changing;	//... and go on, "lop" has become grn or something else than grn
	volatile uint8_t isGrains;	//what m and the memory of the stream are in use for: changed by the main loop while nothing plays
	volatile uint8_t numGrains;	//that play on in the next block
	volatile uint8_t blocks;	//counts
	uint8_t starved;			//no data in the last block
	uint8_t opening;			//no data yet since the hit
	uint32_t frame;				//the next one to read
	float phase;				//between history[][1] and [2]
	float history[2][4];		//of each channel
	//the right channel's share of the voice
	float filter[4];			//s1, s2, a, b
	float declick, lastOut;
	int16_t heldRight;			//sample rate reduction: its last sample
	union
	{
		//the first sectors of a part (sampleStream.headFrame), for a hit that starts there
		uint8_t head[SAMPLE_HEAD_SECTORS * SAMPLE_SECTOR] __attribute__((aligned(4)));
		SampleGrains grains;
	} m;
} SampleSource;

void sampleSource_init(SampleSource* s);
/** this slot has got the engine: the others with it fall silent, the stream belongs to one voice */
void sampleSource_takeOver(const uint8_t slot);
/** a setting (SAMPLE_ROLE_...): as it is stored in the kit, and 0..1 */
void sampleSource_setRole(SampleSource* s, const uint8_t role, const uint8_t value, const float flt);
/** "lop" on 8 or 16: how many equal parts the file has, else 0. "sta" chooses one of them, and a hit plays it once */
uint8_t sampleSource_numSlices(const uint8_t loop);
/** which one a start (0..1) is, from 0 on */
uint8_t sampleSource_slice(const float start, const uint8_t numSlices);
/** the frame of a start (0..1) in the loaded file */
uint32_t sampleSource_startFrame(const float start);
/** the first and the last frame + 1 of the part: it moves towards the beginning if its length doesn't fit */
uint32_t sampleSource_from(const SampleSource* s, const float start);
uint32_t sampleSource_to(const uint32_t from);
/** "lop" is on "grn" and no voice has the engine particle: a kit has either grains or particle. Else it plays as "on" */
uint8_t sampleSource_wantsGrains(const SampleSource* s);
/** the right channel is a different one */
uint8_t sampleSource_isStereo(const SampleSource* s);
/** gets the stream ready for a hit that starts at this frame */
void sampleSource_aim(SampleSource* s, const uint32_t from);
/** a hit: returns 0 if it doesn't start the sample (velocity 0 stops it, "run" lets it go on) */
uint8_t sampleSource_trigger(SampleSource* s, const uint8_t vel);
/** right after a hit that starts: 1 if the old grains go on under it (the tail), so that nothing is cut off */
uint8_t sampleSource_ringsOn(SampleSource* s);
/** the amp envelope has closed */
void sampleSource_rest(SampleSource* s);
/** one block. speed: 1 = as recorded. right: only for a stereo file, NULL mixes it to mono. returns 0 when nothing plays any more */
uint8_t sampleSource_render(SampleSource* s, const uint8_t strike, const float speed, float* left, float* right);

/** stops the stream or the looped sample of a track (muted) / of all tracks (sequencer stopped) with a short fade */
void sampleSource_stopTrack(const uint8_t track);
void sampleSource_stopAll(void);

#endif /* SAMPLESOURCE_H_ */
