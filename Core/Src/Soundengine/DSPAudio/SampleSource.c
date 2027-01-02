/*
 * SampleSource.c
 *
 * Copyright (C) 2026 OLXR2+boris contributors
 * SPDX-License-Identifier: GPL-3.0-only
 *
 * This file is part of the LXR firmware. It is licensed under the GNU General
 * Public License version 3, with the additional permission and terms in
 * NOTICE.md. See LICENSE and NOTICE.md in the root of the repository.
 */
#include "Soundengine/DSPAudio/SampleSource.h"
#include "Soundengine/DSPAudio/VoiceSlot.h"
#include "Soundengine/Sequencer/sequencer.h"
#include "Soundengine/config.h"
#include <string.h>

#define SAMPLE_BLOCK		OUTPUT_DMA_SIZE
#define SAMPLE_MAX_STEP		4.f		//frames per output sample: two octaves up
#define SAMPLE_WAIT_BLOCKS	138		//0.2 s to load a file after a hit
#define SAMPLE_FADE_BLOCKS	4		//5.8 ms
#define SAMPLE_RUN_REST		0.1f	//s. "run": this close to its end a step starts it again, else a loop as long as
									//the pattern would leave out every second pass

#define SAMPLE_MIN_PART		16u		//frames
#define SAMPLE_FADE_IN		44u		//frames, 1 ms: a part that begins or ends within the file
#define SAMPLE_FADE_OUT		132u	//3 ms
#define SAMPLE_READ_TIME	0.04f	//s. Shorter parts are repeated, else the card can't follow

//------------------------------------------------------------------------------------
void sampleSource_init(SampleSource* s)
{
	s->loaded = s->failed = s->wanted = SAMPLE_NONE;
	sampleStream.headFrame = SAMPLE_WHOLE;
}
//------------------------------------------------------------------------------------
void sampleSource_takeOver(const uint8_t slot)
{
	for(uint8_t i=0;i<NUM_VOICE_SLOTS;i++)
	{
		if(i == slot || voiceSlots[i].engine != ENGINE_STREAM)
			continue;
		SampleSource* s = &voiceSlots[i].u.shard.e.sample;
		s->playing = s->waiting = 0;
		s->loaded = SAMPLE_NONE;
	}
}
//------------------------------------------------------------------------------------
void sampleSource_setRole(SampleSource* s, const uint8_t role, const uint8_t value, const float flt)
{
	switch(role)
	{
	case SAMPLE_ROLE_NUMBER:	s->number = value < NUM_SAMPLES ? value : NUM_SAMPLES-1;	break;
	case SAMPLE_ROLE_LOOP:		s->loop = value < NUM_SAMPLE_LOOPS ? value : NUM_SAMPLE_LOOPS-1;	break;
	case SAMPLE_ROLE_FOLDER:	s->folder = value & 127;	break;
	case SAMPLE_ROLE_TRIGGER:	s->run = value != 0;		break;
	case SAMPLE_ROLE_START:		s->start = flt < 0.f ? 0.f : flt > 1.f ? 1.f : flt;		break;
	case SAMPLE_ROLE_LENGTH:	s->length = value < NUM_SAMPLE_LENGTHS ? value : NUM_SAMPLE_LENGTHS-1;	break;
	default:												break;	//(the size of the grains: sampleGrains_setParameter)
	}
}
uint8_t sampleSource_wantsGrains(const SampleSource* s)
{
	if(s->loop != SAMPLE_LOOP_GRAINS)
		return 0;
	for(uint8_t i=0;i<NUM_VOICE_SLOTS;i++)
	{
		if(voiceSlots[i].engine == ENGINE_PARTICLE)
			return 0;
	}
	return 1;
}
uint8_t sampleSource_numSlices(const uint8_t loop)
{
	return loop == SAMPLE_LOOP_SLICES8 ? 8 : loop == SAMPLE_LOOP_SLICES16 ? 16 : 0;
}
uint8_t sampleSource_slice(const float start, const uint8_t numSlices)
{
	//(as from a knob, 0-127: the same number of values for each one)
	return (uint8_t)((uint32_t)(start * 127.f + 0.01f) * numSlices / 128);
}
//the part is played again and again
static uint8_t sampleSource_repeats(const SampleSource* s)
{
	return s->loop == SAMPLE_LOOP_ON || s->loop == SAMPLE_LOOP_GRAINS;
}
uint8_t sampleSource_isStereo(const SampleSource* s)
{
	return s->isGrains ? s->grain[GRAIN_WIDTH] > 0.f : sampleStream.channels == 2;
}
//------------------------------------------------------------------------------------
uint32_t sampleSource_startFrame(const float start)
{
	//(the last step still leaves something. In double: float has 24 bits)
	return (uint32_t)((double)start * (127. / 128.) * sampleStream.numFrames);
}
uint32_t sampleSource_from(const SampleSource* s, const float start)
{
	const uint32_t numFrames = sampleStream.numFrames;
	const uint8_t numSlices = sampleSource_numSlices(s->loop);
	if(numSlices)
		return numFrames / numSlices * sampleSource_slice(start, numSlices);
	const uint32_t part = s->length ? sampleStream.part : SAMPLE_MIN_PART;
	const uint32_t last = part < numFrames ? numFrames - part : 0;
	const uint32_t from = sampleSource_startFrame(start);
	return from < last ? from : last;
}
uint32_t sampleSource_to(const uint32_t from)
{
	return sampleStream.part < sampleStream.numFrames - from ? from + sampleStream.part : sampleStream.numFrames;
}
//the length of the part at this speed. step: frames per output sample
static void sampleSource_measure(const SampleSource* s, const float step)
{
	sampleStream.least = (uint32_t)(SAMPLE_READ_TIME * REAL_FS * step);
	const uint8_t numSlices = sampleSource_numSlices(s->loop);
	const uint32_t most = numSlices ? sampleStream.numFrames / numSlices : SAMPLE_WHOLE;
	if(s->length == 0)
	{
		sampleStream.part = most;
		return;
	}
	const uint16_t bpm = seq_getBpm();
	const float frames = (float)(1u << (s->length - 1)) * (15.f * REAL_FS) / (bpm ? bpm : 1) * step + 0.5f;	//a step is a 16th
	sampleStream.part = frames < SAMPLE_MIN_PART ? SAMPLE_MIN_PART : frames > 4e9f ? SAMPLE_WHOLE : (uint32_t)frames;
	if(sampleStream.part > most)
		sampleStream.part = most;
}
//------------------------------------------------------------------------------------
void sampleSource_aim(SampleSource* s, const uint32_t from)
{
	const uint32_t to = sampleSource_to(from);
	const uint32_t sector = from == sampleStream.headFrame ? sampleStream.headSector + sampleStream.headSectors : sampleStream_sector(from);
	sampleStream.first = sampleStream_pass(from, to, sector, 0);
	sampleStream.consumed = 0;
	sampleStream.generation++;
}
static void sampleSource_end(SampleSource* s)
{
	sampleSource_aim(s, sampleSource_from(s, s->start));	//the main loop gets ready for the next hit
	s->playing = 0;
	s->stop = 0;
	s->numGrains = 0;
}
//one block of the fade out is over
static void sampleSource_nextStop(SampleSource* s)
{
	if(++s->stop <= SAMPLE_FADE_BLOCKS)
		return;
	sampleSource_end(s);
	if(s->changing)
	{
		s->changing = 0;
		s->wanted = s->number;
		s->wantedStart = s->start;
		s->waiting = SAMPLE_WAIT_BLOCKS;
	}
}
//------------------------------------------------------------------------------------
uint8_t sampleSource_trigger(SampleSource* s, const uint8_t vel)
{
	s->changing = 0;
	if(vel == 0)
	{
		s->stop = 1;
		return 0;
	}
	if(s->run && s->playing && !s->stop && s->number == s->loaded && s->folder == sampleStream.folder
			&& (sampleSource_repeats(s) || s->frame + (uint32_t)(SAMPLE_RUN_REST * sampleStream.rate) < sampleStream.pass.to))
		return 0;
	s->wanted = s->number;
	s->wantedStart = s->start;
	s->stop = 0;
	return 1;
}
//------------------------------------------------------------------------------------
uint8_t sampleSource_ringsOn(SampleSource* s)
{
	if(!s->isGrains)
		return 0;
	const uint8_t rings = s->playing && !s->waiting && s->loaded == s->wanted && s->folder == sampleStream.folder && sampleSource_wantsGrains(s)
			&& sampleGrains_rings(s, sampleSource_from(s, s->wantedStart));
	s->m.grains.carry = rings;		//(the level: Shard_calcSyncBlock)
	return rings;
}
//------------------------------------------------------------------------------------
void sampleSource_rest(SampleSource* s)
{
	s->waiting = 0;
	s->changing = 0;
	if(s->playing)
		sampleSource_end(s);
}
//------------------------------------------------------------------------------------
//the first and the last frames of a part are faded, except where the file itself begins and ends
static uint32_t sampleSource_edge(const SampleSource* s, float* gain, float* gainStep)
{
	const SamplePass* const p = &sampleStream.pass;
	const uint32_t half = (p->to - p->from) / 2;
	const uint32_t in = p->from == 0 ? 0 : half < SAMPLE_FADE_IN ? half : SAMPLE_FADE_IN;
	const uint32_t out = p->to == sampleStream.numFrames && (p->from == 0 || !sampleSource_repeats(s)) ? 0 : half < SAMPLE_FADE_OUT ? half : SAMPLE_FADE_OUT;
	if(s->frame < p->from + in)
	{
		*gainStep = 1.f / in;
		*gain = (s->frame - p->from) * *gainStep;
		return p->from + in - s->frame;
	}
	if(s->frame < p->to - out)
	{
		*gain = 1.f;
		*gainStep = 0.f;
		return p->to - out - s->frame;
	}
	*gainStep = -1.f / out;
	*gain = (p->to - s->frame) * (1.f / out);
	return p->to - s->frame;
}
//The next frame: returns how many follow it there without a break, 0 if they aren't there yet. copy: for a frame on
//both sides of a border, 6 bytes. gain: of the first one, it changes by gainStep per frame
static uint32_t sampleSource_find(SampleSource* s, const uint8_t** data, uint8_t* copy, float* gain, float* gainStep)
{
	static const uint8_t silence[6];
	SamplePass* const p = &sampleStream.pass;
	if(s->frame >= p->to)
	{
		if(p->repeats > 1 && sampleSource_repeats(s))
			p->repeats--;
		else if(!sampleSource_repeats(s))
		{
			*data = silence;
			*gain = *gainStep = 0.f;
			return 1;
		}
		else
		{
			if(sampleStream.ready != sampleStream.generation || sampleStream.numTaken == sampleStream.numPasses)
				return 0;
			*p = sampleStream.passes[sampleStream.numTaken++ % SAMPLE_PASSES];
			sampleStream.consumed = p->base;
		}
		s->frame = p->from;
	}
	const uint32_t size = sampleStream.sampleBytes * sampleStream.channels;
	const uint32_t pos = sampleStream.firstByte + s->frame * size;
	const uint32_t first = pos / SAMPLE_SECTOR, last = (pos + size - 1) / SAMPLE_SECTOR;
	uint32_t num;
	if(last >= p->sector)
	{
		if(sampleStream.ready != sampleStream.generation || (int32_t)(sampleStream.written - (p->base + last - p->sector)) <= 0)
			return 0;
		if(first >= p->sector && p->repeats <= 1)
			sampleStream.consumed = p->base + first - p->sector;
	}
	#define SECTOR_DATA(n)	((n) < p->sector ? &s->m.head[((n) - sampleStream.headSector) * SAMPLE_SECTOR] : &sampleStream_ring[(p->base + (n) - p->sector) % SAMPLE_RING_SECTORS * SAMPLE_SECTOR])
	if(first == last)
	{
		*data = SECTOR_DATA(first) + pos % SAMPLE_SECTOR;
		num = (SAMPLE_SECTOR - pos % SAMPLE_SECTOR) / size;
	}
	else
	{
		for(uint32_t i=0;i<size;i++)
			copy[i] = SECTOR_DATA((pos + i) / SAMPLE_SECTOR)[(pos + i) % SAMPLE_SECTOR];
		*data = copy;
		num = 1;
	}
	const uint32_t same = sampleSource_edge(s, gain, gainStep);
	return num < same ? num : same;
}
static inline float sampleSource_value(const uint8_t* p, const uint8_t sampleBytes, const uint8_t isBig)
{
	if(sampleBytes == 2)
	{
		uint16_t x;
		memcpy(&x, p, 2);
		if(isBig)
			x = __builtin_bswap16(x);
		return (int16_t)x * (1.f / 32768.f);
	}
	return (int32_t)((uint32_t)p[isBig ? 2 : 0] << 8 | (uint32_t)p[1] << 16 | (uint32_t)p[isBig ? 0 : 2] << 24) * (1.f / 2147483648.f);
}
//------------------------------------------------------------------------------------
//the next frames into one block, cubic (Hermite) between the frames b and c. returns 0 if the card is late: goes on from
//there in the next block. Inlined for each format
static inline __attribute__((always_inline)) uint8_t sampleSource_play(SampleSource* s, const float step, float gain, const float gainStep,
		float* left, float* right, const uint8_t channels, const uint8_t bytes)
{
	float h[2][4];
	memcpy(h, s->history, sizeof(h));
	float t = s->phase;
	const uint8_t isBig = sampleStream.isBig;
	const uint8_t* data = NULL;
	uint8_t copy[6];
	uint32_t num = 0;
	float edge = 1.f, edgeStep = 0.f;
	uint8_t inTime = 1;
	for(uint32_t i=0;i<SAMPLE_BLOCK;i++)
	{
		while(t >= 1.f)
		{
			if(num == 0)
			{
				num = sampleSource_find(s, &data, copy, &edge, &edgeStep);
				if(num == 0)
				{
					inTime = 0;
					goto late;
				}
			}
			for(uint32_t c=0;c<channels;c++)
			{
				h[c][0] = h[c][1];
				h[c][1] = h[c][2];
				h[c][2] = h[c][3];
				h[c][3] = sampleSource_value(data + c * bytes, bytes, isBig) * edge;
			}
			edge += edgeStep;
			data += channels * bytes;
			num--;
			s->frame++;
			t -= 1.f;
		}
		gain += gainStep;
		float y[2];
		for(uint32_t c=0;c<channels;c++)
		{
			const float slope = (h[c][2] - h[c][0]) * 0.5f;
			const float v = h[c][1] - h[c][2];
			const float w = slope + v;
			const float x = w + v + (h[c][3] - h[c][1]) * 0.5f;
			y[c] = (((x * t) - (w + x)) * t + slope) * t + h[c][1];
		}
		if(channels == 1)
			left[i] = gain * y[0];
		else if(right)
		{
			left[i] = gain * y[0];
			right[i] = gain * y[1];
		}
		else
			left[i] = gain * 0.5f * (y[0] + y[1]);
		t += step;
	}
late:
	s->phase = t;
	memcpy(s->history, h, sizeof(h));
	return inTime;
}
//------------------------------------------------------------------------------------
static void sampleSource_start(SampleSource* s)
{
	//the ring may already have this part from its beginning on
	const uint32_t from = sampleSource_from(s, s->wantedStart);
	const SamplePass* const first = &sampleStream.first;
	if(s->playing || sampleStream.consumed != 0 || first->from != from || first->to != sampleSource_to(from))
		sampleSource_aim(s, from);
	s->stop = 0;
	s->starved = 0;
	s->opening = 1;
	sampleStream.pass = sampleStream.first;
	sampleStream.numTaken = 0;
	s->frame = sampleStream.pass.from;
	s->phase = 3.f;			//the first three frames come first
	memset(s->history, 0, sizeof(s->history));
	s->playing = 1;
}
//------------------------------------------------------------------------------------
uint8_t sampleSource_render(SampleSource* s, const uint8_t strike, const float speed, float* left, float* right)
{
	memset(left, 0, SAMPLE_BLOCK * sizeof(float));
	if(right)
		memset(right, 0, SAMPLE_BLOCK * sizeof(float));

	float step = speed * sampleStream.rate * (1.f / REAL_FS);
	if(!(step < SAMPLE_MAX_STEP)) step = SAMPLE_MAX_STEP;
	//(the grains walk through the part at the speed of the file, at any pitch)
	sampleSource_measure(s, s->isGrains ? sampleStream.rate * (1.f / REAL_FS) : step);
	s->blocks++;
	const uint8_t isReady = s->isGrains == sampleSource_wantsGrains(s);		//else the main loop has to change it first
	if(!isReady && s->playing && !s->stop && !strike)
	{
		//"lop" was turned: fade out, then it goes on the other way
		s->stop = 1;
		s->changing = 1;
	}
	uint8_t starts = 0;
	if(strike)
		s->waiting = SAMPLE_WAIT_BLOCKS;
	if(s->waiting)
	{
		const uint8_t listed = s->folder == sampleStream.folder;	//else the numbers still mean other files
		if((s->stop && !s->changing) || (listed && s->failed == s->wanted))
			s->waiting = 0;
		else if(listed && s->loaded == s->wanted && isReady)
		{
			s->waiting = 0;
			sampleSource_start(s);
			starts = 1;
		}
		else
		{
			//another file than the one that plays
			if(s->playing)
				sampleSource_end(s);
			s->waiting--;
			return s->waiting != 0;
		}
	}
	if(!s->playing)
	{
		s->stop = 0;
		return 0;
	}
	sampleStream.loop = sampleSource_repeats(s);

	float gain = 1.f, gainStep = 0.f;
	if(s->stop)
	{
		gain = 1.f - (s->stop - 1) * (1.f / SAMPLE_FADE_BLOCKS);
		gainStep = -1.f / (SAMPLE_FADE_BLOCKS * SAMPLE_BLOCK);
	}
	if(s->isGrains)
	{
		sampleGrains_render(s, starts, step, left, right);
		if(s->stop)
		{
			for(uint32_t i=0;i<SAMPLE_BLOCK;i++)
			{
				gain += gainStep;
				left[i] *= gain;
				if(right)
					right[i] *= gain;
			}
			sampleSource_nextStop(s);
		}
		return s->playing || s->waiting;
	}
	uint8_t inTime;
	if(sampleStream.sampleBytes == 2)
		inTime = sampleStream.channels == 2 ? sampleSource_play(s, step, gain, gainStep, left, right, 2, 2) :
				sampleSource_play(s, step, gain, gainStep, left, right, 1, 2);
	else
		inTime = sampleStream.channels == 2 ? sampleSource_play(s, step, gain, gainStep, left, right, 2, 3) :
				sampleSource_play(s, step, gain, gainStep, left, right, 1, 3);
	//(a hit where the head doesn't begin has to wait for the card)
	if(inTime)
		s->opening = 0;
	const uint8_t starved = !inTime && !s->opening;
	if(starved && !s->starved)
		sampleStream_stats.gaps++;
	s->starved = starved;

	//how close it was, except where the part ends
	const uint32_t sector = sampleStream_sector(s->frame), end = sampleStream_sector(sampleStream.pass.to);
	if(!s->opening && sector >= sampleStream.pass.sector && (sampleStream.loop ? end - sampleStream.pass.sector > 2*SAMPLE_RING_SECTORS : sector + SAMPLE_RING_SECTORS < end))
	{
		const uint32_t filled = sampleStream.ready == sampleStream.generation ? sampleStream.written - sampleStream.consumed : 0;
		if(filled < sampleStream_stats.lowest)
			sampleStream_stats.lowest = filled;
	}

	if(s->stop)
		sampleSource_nextStop(s);
	else if(!sampleStream.loop && s->frame >= sampleStream.pass.to + 3)
		sampleSource_end(s);
	return s->playing || s->waiting;
}
//------------------------------------------------------------------------------------
void sampleSource_stopTrack(const uint8_t track)
{
	const uint8_t slot = track < NUM_VOICE_SLOTS ? track : NUM_VOICE_SLOTS-1;
	if(voiceSlots[slot].engine == ENGINE_WAVETABLE)
	{
		wavetable_stop(&voiceSlots[slot].u.shard.e.wavetable);
		return;
	}
	if(voiceSlots[slot].engine != ENGINE_STREAM)
		return;
	SampleSource* s = &voiceSlots[slot].u.shard.e.sample;
	s->changing = 0;
	if(!s->stop)
		s->stop = 1;
}
void sampleSource_stopAll(void)
{
	for(uint8_t i=0;i<NUM_VOICE_SLOTS;i++)
		sampleSource_stopTrack(i);
}
