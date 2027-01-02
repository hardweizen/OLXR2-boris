/*
 * SampleSlices.c
 *
 * Copyright (C) 2026 OLXR2+boris contributors
 * SPDX-License-Identifier: GPL-3.0-only
 *
 * This file is part of the LXR firmware. It is licensed under the GNU General
 * Public License version 3, with the additional permission and terms in
 * NOTICE.md. See LICENSE and NOTICE.md in the root of the repository.
 */
#include "Soundengine/DSPAudio/SampleSlices.h"
#include "Soundengine/SampleStream.h"
#include <string.h>

#define MAX_SECONDS		30			//longer files keep equal slices
#define MIN_FRAMES		2048u
#define HOPS_PER_S		690.f		//the level is measured every 1.45 ms
#define DISTANCE		28			//hops, 40 ms: of two attacks this close only the stronger one counts
#define DECAY			0.9714f		//per hop: the level that an attack has to exceed falls by half in 35 ms
#define EXCEED			1.2f
#define HIGHS			2.f			//weight of the highs: a hat is quieter than a kick, and an attack all the same
#define WEAKEST			0.03f		//of the strongest attack
#define RISE			0.25f		//an attack begins where it has this part of its strength
#define RISE_HOPS		8			//power of 2

#define MAX_CUTS		(SAMPLE_SLICES_MAX - 1)

//in the order of the file. Each one's rank by strength: 8 slices need the first 7, and so on
static uint32_t slices_cut[MAX_CUTS];
static uint8_t slices_rank[MAX_CUTS];
static volatile uint8_t slices_ready;

static struct
{
	uint32_t sector;			//the next one
	uint32_t frame;
	uint8_t numCarried;			//bytes of a frame that goes on in the next piece
	uint8_t carried[6];
	uint8_t num;				//cuts
	float strength[MAX_CUTS];
	//this hop
	uint32_t hopFrames;
	uint32_t inHop;
	uint32_t sum, sumHighs;
	int32_t last;
	//the last ones
	uint32_t hop;
	float level, levelHighs;
	float rise[RISE_HOPS];
	//the attack that waits for a stronger one
	float peak;
	uint32_t peakHop, peakStart;
} find;

//------------------------------------------------------------------------------------
void sampleSlices_reset(void)
{
	slices_ready = 0;
	memset(&find, 0, sizeof(find));
	find.hopFrames = (uint32_t)(sampleStream.rate * (1.f / HOPS_PER_S));
	if(find.hopFrames < 16)
		find.hopFrames = 16;
}
uint8_t sampleSlices_isReady(void)
{
	return slices_ready;
}
uint8_t sampleSlices_wants(uint32_t* sector)
{
	*sector = find.sector;
	return !slices_ready && sampleStream.numFrames >= MIN_FRAMES && sampleStream.numFrames <= MAX_SECONDS * sampleStream.rate && find.sector < sampleStream.numSectors;
}
//------------------------------------------------------------------------------------
static void slices_remove(const uint32_t i)
{
	find.num--;
	memmove(&slices_cut[i], &slices_cut[i+1], (find.num - i) * sizeof(slices_cut[0]));
	memmove(&find.strength[i], &find.strength[i+1], (find.num - i) * sizeof(find.strength[0]));
}
//keeps the strongest ones
static void slices_add(const uint32_t frame, const float strength)
{
	if(find.num == MAX_CUTS)
	{
		uint32_t weakest = 0;
		for(uint32_t i=1;i<MAX_CUTS;i++)
		{
			if(find.strength[i] < find.strength[weakest])
				weakest = i;
		}
		if(find.strength[weakest] >= strength)
			return;
		slices_remove(weakest);
	}
	slices_cut[find.num] = frame;
	find.strength[find.num++] = strength;
}
static void slices_commit(void)
{
	//(one hop earlier: the slice is faded in, and the level says only in which hop it begins. The start of the file is a cut anyway)
	if(find.peak > 0.f && find.peakStart > DISTANCE && find.peakStart * find.hopFrames < sampleStream.numFrames)
		slices_add((find.peakStart - 1) * find.hopFrames, find.peak);
	find.peak = 0.f;
}
//how far the level is above that of the sound before
static inline float slices_exceed(float* level, const float now)
{
	const float over = now - EXCEED * *level;
	*level *= DECAY;
	if(now > *level)
		*level = now;
	return over > 0.f ? over : 0.f;
}
static void slices_hop(void)
{
	const float scale = 1.f / find.hopFrames;
	const float rise = slices_exceed(&find.level, find.sum * scale) + HIGHS * slices_exceed(&find.levelHighs, find.sumHighs * scale);
	find.sum = find.sumHighs = find.inHop = 0;
	if(find.peak > 0.f && find.hop - find.peakHop >= DISTANCE)
		slices_commit();
	if(rise > find.peak)
	{
		find.peak = rise;
		find.peakHop = find.peakStart = find.hop;
		for(uint32_t i=1;i<RISE_HOPS && i<=find.hop && find.rise[(find.hop - i) % RISE_HOPS] > rise * RISE;i++)
			find.peakStart = find.hop - i;
	}
	find.rise[find.hop++ % RISE_HOPS] = rise;
}
//the whole file has been read
static void slices_finish(void)
{
	slices_commit();
	float strongest = 0.f;
	for(uint32_t i=0;i<find.num;i++)
	{
		if(find.strength[i] > strongest)
			strongest = find.strength[i];
	}
	for(uint32_t i=find.num;i-->0;)
	{
		if(find.strength[i] < strongest * WEAKEST)
			slices_remove(i);
	}
	for(uint32_t i=0;i<find.num;i++)
	{
		slices_rank[i] = 0;
		for(uint32_t k=0;k<find.num;k++)
			slices_rank[i] += find.strength[k] > find.strength[i] || (find.strength[k] == find.strength[i] && k < i);
	}
	//not enough: the longest slice in two halves, again and again
	for(;find.num<MAX_CUTS;find.num++)
	{
		uint32_t longest = 0, place = 0, from = 0, cut = 0;
		for(uint32_t i=0;i<=find.num;i++)
		{
			const uint32_t to = i < find.num ? slices_cut[i] : sampleStream.numFrames;
			if(to - from > longest)
			{
				longest = to - from;
				place = i;
				cut = from + longest / 2;
			}
			from = to;
		}
		memmove(&slices_cut[place+1], &slices_cut[place], (find.num - place) * sizeof(slices_cut[0]));
		memmove(&slices_rank[place+1], &slices_rank[place], find.num - place);
		slices_cut[place] = cut;
		slices_rank[place] = find.num;
	}
	slices_ready = 1;
}
//------------------------------------------------------------------------------------
static inline int32_t slices_value(const uint8_t* p)
{
	//(the upper 16 bits)
	return sampleStream.isBig ? (int16_t)(p[0] << 8 | p[1]) : (int16_t)(p[sampleStream.sampleBytes - 1] << 8 | p[sampleStream.sampleBytes - 2]);
}
static void slices_frame(const uint8_t* p)
{
	int32_t x = slices_value(p);
	if(sampleStream.channels == 2)
		x = (x + slices_value(p + sampleStream.sampleBytes)) / 2;
	const int32_t d = x - find.last;
	find.last = x;
	find.sum += (uint32_t)(x < 0 ? -x : x);
	find.sumHighs += (uint32_t)(d < 0 ? -d : d);
	if(++find.inHop == find.hopFrames)
		slices_hop();
	find.frame++;
}
void sampleSlices_feed(const uint8_t* data, const uint32_t numSectors)
{
	const uint32_t size = sampleStream.sampleBytes * sampleStream.channels;
	const uint8_t* const end = data + numSectors * SAMPLE_SECTOR;
	if(find.sector == 0)
		data += sampleStream.firstByte;
	find.sector += numSectors;
	if(find.numCarried)
	{
		while(find.numCarried < size)
			find.carried[find.numCarried++] = *data++;
		find.numCarried = 0;
		slices_frame(find.carried);
	}
	for(;find.frame < sampleStream.numFrames && data + size <= end;data+=size)
		slices_frame(data);
	if(find.frame < sampleStream.numFrames)
	{
		while(data < end)
			find.carried[find.numCarried++] = *data++;
	}
	else if(!slices_ready)
		slices_finish();
}
//------------------------------------------------------------------------------------
uint32_t sampleSlices_from(const uint8_t slice, const uint8_t numSlices)
{
	if(slice == 0)
		return 0;
	uint8_t num = 0;
	for(uint32_t i=0;i<MAX_CUTS;i++)
	{
		if(slices_rank[i] < numSlices - 1 && ++num == slice)
			return slices_cut[i];
	}
	return 0;
}
uint32_t sampleSlices_to(const uint32_t frame, const uint8_t numSlices)
{
	for(uint32_t i=0;i<MAX_CUTS;i++)
	{
		if(slices_rank[i] < numSlices - 1 && slices_cut[i] > frame)
			return slices_cut[i];
	}
	return sampleStream.numFrames;
}
