/*
 * SampleGrains.c
 *
 * Copyright (C) 2026 OLXR2+boris contributors
 * SPDX-License-Identifier: GPL-3.0-only
 *
 * This file is part of the LXR firmware. It is licensed under the GNU General
 * Public License version 3, with the additional permission and terms in
 * NOTICE.md. See LICENSE and NOTICE.md in the root of the repository.
 */
#include "Soundengine/DSPAudio/SampleGrains.h"
#include "Soundengine/DSPAudio/VoiceSlot.h"
#include "Soundengine/config.h"
#include <math.h>
#include <string.h>

#define GRAIN_BLOCK			OUTPUT_DMA_SIZE
#define GRAIN_MAX_STEP		4.f
#define GRAIN_LEVEL			1.4f
#define GRAIN_MIN_GAP		8.f			//samples
//The first grain fades in quickly, it may start in the middle of a wave. In samples: after a hit at the start of the file, at another
//place in the file, after a jump
#define GRAIN_ATTACK_START	4.f
#define GRAIN_ATTACK_HIT	44.f
#define GRAIN_ATTACK_JUMP	400.f
#define GRAIN_FIRST_LENGTH	2048.f		//near the end of the file it begins before the place to get this long
#define GRAIN_ATTACK_TAIL	132.f		//a hit into the tail of the last one: softer
#define GRAIN_KNEE			0.75f		//two clouds at once: louder than this part of the most is rounded off
#define GRAIN_LEAVE_BLOCKS	6			//the fade out before a jump, 9 ms
_Static_assert(SAMPLE_WINDOW_MIRROR >= GRAIN_BLOCK * 4 + 2, "a grain reads past the end of the window");

//8 bit to 16 bit (mu-law), sampleStream_compress is the other way
#define MU(x)		(int16_t)((x) & 128 ? MU_SIZE(x) : -MU_SIZE(x))
#define MU_SIZE(x)	((((~(x) & 15) * 8 + 132) << (~(x) >> 4 & 7)) - 132)
#define MU4(x)		MU(x), MU((x)+1), MU((x)+2), MU((x)+3)
#define MU16(x)		MU4(x), MU4((x)+4), MU4((x)+8), MU4((x)+12)
#define MU64(x)		MU16(x), MU16((x)+16), MU16((x)+32), MU16((x)+48)
static const int16_t grains_expand[256] = { MU64(0), MU64(64), MU64(128), MU64(192) };

//------------------------------------------------------------------------------------
void sampleGrains_init(SampleSource* s)
{
	memset(&s->m.grains, 0, sizeof(s->m.grains));
	s->m.grains.noise = 12345;
	s->numGrains = 0;
}
//------------------------------------------------------------------------------------
uint8_t sampleGrains_setting(const uint16_t par, uint8_t* slot)
{
	static const uint8_t groups[][2] = { { PAR_PWM_1, GRAIN_DENSITY }, { PAR_TRANS1_WAVE, GRAIN_SPEED }, { PAR_TRANS1_VOL, GRAIN_PITCH }, { PAR_TRANS1_FREQ, GRAIN_WIDTH } };
	static const uint8_t spread[NUM_VOICE_SLOTS] = { PAR_OSC_WAVE_DRUM1, PAR_OSC_WAVE_DRUM2, PAR_OSC_WAVE_DRUM3, PAR_OSC_WAVE_SNARE, PAR_WAVE1_CYM, PAR_WAVE1_HH };
	for(uint8_t i=0;i<sizeof(groups)/sizeof(groups[0]);i++)
	{
		const uint16_t offset = par - groups[i][0];		//(below: very large)
		if(offset < NUM_VOICE_SLOTS)
		{
			*slot = (uint8_t)offset;
			return groups[i][1];
		}
	}
	if(par == PAR_GRAIN_TAIL)
	{
		*slot = sampleStream_slot();
		return *slot < NUM_VOICE_SLOTS ? GRAIN_TAIL : NUM_GRAIN_SETTINGS;
	}
	for(uint8_t i=0;i<NUM_VOICE_SLOTS;i++)
	{
		if(par != spread[i] && par != slot_rolePar[i][SAMPLE_ROLE_SIZE])
			continue;
		*slot = i;
		return par == spread[i] ? GRAIN_SPREAD : GRAIN_SIZE;
	}
	return NUM_GRAIN_SETTINGS;
}
void sampleGrains_setParameter(const uint16_t par, const float value)
{
	const uint8_t streamSlot = sampleStream_slot();
	if(streamSlot >= NUM_VOICE_SLOTS)
		return;		//the usual case: quick
	uint8_t slot = 0;
	const uint8_t setting = sampleGrains_setting(par, &slot);
	if(setting < NUM_GRAIN_SETTINGS && voiceSlots[slot].engine == ENGINE_STREAM)
		voiceSlots[slot].u.shard.e.sample.grain[setting] = value < 0.f ? 0.f : value > 1.f ? 1.f : value;
}
//------------------------------------------------------------------------------------
float sampleGrains_length(const float size)		{ return 5.f * powf(100.f, size); }
float sampleGrains_tail(const float tail)		{ return tail > 0.f ? 50.f * powf(100.f, tail) : 0.f; }
float sampleGrains_overlap(const float density)	{ return 0.5f * powf(24.f, density); }
//------------------------------------------------------------------------------------
static float grains_random(SampleGrains* g)		//-1..1
{
	g->noise = g->noise * 1664525u + 1013904223u;
	return (int32_t)g->noise * (1.f / 2147483648.f);
}
//------------------------------------------------------------------------------------
typedef struct
{
	float length;		//samples
	float step;			//frames per sample
	float walk;			//the place, frames per sample
	float level;
	uint32_t place;
	uint32_t from, to;	//the window that is wanted around the place
	float width;
} GrainPlan;

//old: of the tail
static void grains_start(SampleSource* s, const GrainPlan* p, const uint8_t at, const uint8_t old)
{
	SampleGrains* const gs = &s->m.grains;
	SampleGrain* g = NULL;
	uint8_t num = 0;
	for(uint8_t i=0;i<SAMPLE_GRAINS_MAX;i++)
	{
		if(!gs->grain[i].active)
			g = &gs->grain[i];
		else if(old || !gs->grain[i].old)
			num++;
	}
	if(!g || num >= SAMPLE_GRAINS)
		return;

	const uint8_t first = old ? GRAIN_OPENING_NO : gs->opening;
	float step = p->step;
	const float pitch = s->grain[GRAIN_PITCH];
	const float r = grains_random(gs);
	if(!first)
	{
		if(pitch <= 0.5f)
			step *= 1.f + r * pitch * 0.1189f;		//up to a semitone
		else if(fabsf(r) < 2.f * pitch - 1.f)
		{
			static const float interval[4] = { 2.f, 0.5f, 1.5f, 2.f };
			step *= interval[gs->noise >> 9 & 3];
		}
	}
	if(step > GRAIN_MAX_STEP)
		step = GRAIN_MAX_STEP;

	//All of it has to be in the window, which moves with the place. Behind the place as far as it can go: below and above are the
	//frames it may begin at, seen from the place
	const float above = step + (p->walk < 0.f ? -p->walk : 0.f), below = p->walk > step ? p->walk - step : 0.f;
	const float before = (float)(p->place - p->from), behind = (float)(p->to - p->place) - 4.f;
	float length = p->length;
	float room = before + behind;
	if(first)	//(at the place, except near the end of the file: what is left there would be a click)
	{
		const float least = (length < GRAIN_FIRST_LENGTH ? length : GRAIN_FIRST_LENGTH) * (above + below);
		room = behind > least ? behind : least < room ? least : room;
	}
	if(length * (above + below) > room)
		length = room / (above + below);
	if(length < 2.f)
		return;
	const float spread = first ? 0.f : s->grain[GRAIN_SPREAD];
	const float lowest = below * length - before, highest = behind - above * length;
	float offset = spread > 0.f ? grains_random(gs) * spread * spread * SAMPLE_WINDOW_BEFORE : 0.f;
	if(offset > highest) offset = highest;
	if(offset < lowest) offset = lowest;
	int32_t from = (int32_t)p->place + (int32_t)offset;

	//what of it is there already
	const SampleWindow* const w = &sampleStream.window;
	const int32_t low = (int32_t)w->from, high = (int32_t)w->to;
	float soon = length < 3*GRAIN_BLOCK ? length : 3*GRAIN_BLOCK;
	const int32_t need = (int32_t)(soon * step) + 3;
	if(from + need > high) from = high - need;
	if(from < low) from = low;
	if(from + need > high)
		return;

	g->at = (uint32_t)from;
	g->frac = 0.f;
	g->step = step;
	g->x = 0.f;
	g->dx = 1.f / length;
	const float pan = first ? 0.f : grains_random(gs) * p->width;
	g->left = p->level * (pan > 0.f ? 1.f - pan : 1.f);
	g->right = p->level * (pan < 0.f ? 1.f + pan : 1.f);
	g->start = at;
	g->attack = 0.f;
	if(first)
	{
		const float samples = first == GRAIN_OPENING_JUMP ? GRAIN_ATTACK_JUMP : gs->tail > 0.f ? GRAIN_ATTACK_TAIL :
				p->place == 0 ? GRAIN_ATTACK_START : GRAIN_ATTACK_HIT;
		g->attack = samples * 2.f < length ? length / samples : 2.f;
	}
	g->active = 1;
	g->old = old;
	g->rest = 0.f;
	if(!old)
		gs->opening = 0;
}
//------------------------------------------------------------------------------------
//fade: it ends with this block
static inline __attribute__((always_inline)) void grains_play(SampleGrain* g, const uint8_t fade, float* left, float* right, const uint8_t stereo)
{
	const uint8_t* const data = &sampleStream_window[g->at % SAMPLE_WINDOW_FRAMES];
	const float step = g->step, dx = g->dx;
	float t = g->frac, x = g->x;
	float l = stereo ? g->left : 0.5f * (g->left + g->right), r = g->right;
	const uint8_t ends = fade || (g->rest > 0.f && g->rest <= GRAIN_BLOCK);
	const float fall = ends ? 1.f / GRAIN_BLOCK : g->rest > 0.f ? 1.f / g->rest : 0.f;
	const float dl = l * fall, dr = r * fall;
	const float attack = g->attack;
	for(uint32_t i=g->start;i<GRAIN_BLOCK;i++)
	{
		const uint32_t n = (uint32_t)t;
		const float a = grains_expand[data[n]], b = grains_expand[data[n+1]];
		float level = 4.f * x * (1.f - x);
		if(attack != 0.f && x < 0.5f)
			level = x * attack < 1.f ? x * attack : 1.f;
		const float y = (a + (b - a) * (t - (float)n)) * level;
		left[i] += y * l;
		l -= dl;
		if(stereo)
		{
			right[i] += y * r;
			r -= dr;
		}
		t += step;
		x += dx;
		if(x >= 1.f)
		{
			g->active = 0;
			return;
		}
	}
	const uint32_t n = (uint32_t)t;
	g->at += n;
	g->frac = t - (float)n;
	g->x = x;
	g->start = 0;
	if(g->rest > 0.f)
	{
		const float gain = 1.f - GRAIN_BLOCK * fall;
		g->left *= gain;
		g->right *= gain;
		g->rest -= GRAIN_BLOCK;
	}
	if(ends)
		g->active = 0;
}
//------------------------------------------------------------------------------------
uint8_t sampleGrains_rings(const SampleSource* s, const uint32_t from)
{
	const SampleWindow* const w = &sampleStream.window;
	return s->grain[GRAIN_TAIL] > 0.f && s->numGrains && !s->m.grains.leaving && from >= w->from && from < w->to
			&& (w->to == sampleStream.numFrames || w->to - from > 16*GRAIN_BLOCK);
}
//------------------------------------------------------------------------------------
//a hit: the cloud of the last one becomes the tail. What is left of an earlier tail ends with its grains
static void grains_keep(SampleSource* s, const float carry)
{
	SampleGrains* const gs = &s->m.grains;
	const float samples = sampleGrains_tail(s->grain[GRAIN_TAIL]) * (0.001f * REAL_FS);
	for(SampleGrain* g=gs->grain;g<&gs->grain[SAMPLE_GRAINS_MAX];g++)
	{
		if(!g->active)
			continue;
		if(!g->old)
			g->old = 1;
		g->left *= carry;
		g->right *= carry;
		if(!(g->rest > 0.f && g->rest < samples))
			g->rest = samples;
	}
	gs->oldPlace = gs->place;
	gs->oldWait = gs->wait;
	gs->tail = carry;
	gs->tailStep = carry * GRAIN_BLOCK / samples;
}
//more than 12: the ones that are closest to their end make room
static void grains_limit(SampleGrains* gs, const float length)
{
	uint8_t num = 0;
	for(uint8_t i=0;i<SAMPLE_GRAINS_MAX;i++)
		num += gs->grain[i].active;
	const float rest = length < 3*512.f ? length * (1.f / 3.f) : 512.f;
	while(num-- > SAMPLE_GRAINS)
	{
		SampleGrain* last = NULL;
		for(SampleGrain* g=gs->grain;g<&gs->grain[SAMPLE_GRAINS_MAX];g++)
		{
			if(g->active && g->old == 1 && (!last || g->x > last->x))
				last = g;
		}
		if(!last)
			return;
		last->old = 2;		//(not again)
		if(!(last->rest > 0.f && last->rest < rest))
			last->rest = rest;
	}
}
//most: where the voice would clip
static inline __attribute__((always_inline)) float grains_round(float x, const float most, const float toMost)
{
	x *= toMost;
	const float over = (fabsf(x) - GRAIN_KNEE) * (1.f / (1.f - GRAIN_KNEE));
	if(over > 0.f)
	{
		const float y = GRAIN_KNEE + (1.f - GRAIN_KNEE) * over / (1.f + over);
		x = x < 0.f ? -y : y;
	}
	return x * most;
}
//------------------------------------------------------------------------------------
void sampleGrains_render(SampleSource* s, const uint8_t strike, const float step, float* left, float* right)
{
	SampleGrains* const gs = &s->m.grains;
	const SampleWindow* const w = &sampleStream.window;
	if(strike)
	{
		if(gs->carry > 0.f)
			grains_keep(s, gs->carry);
		else
		{
			for(uint8_t i=0;i<SAMPLE_GRAINS_MAX;i++)
				gs->grain[i].active = 0;
			gs->tail = 0.f;
		}
		gs->carry = 0.f;
		gs->opening = GRAIN_OPENING_HIT;
		gs->leaving = 0;
		gs->walked = 0.f;
		gs->wait = 0.f;
	}

	//the place: it goes through the part again and again
	const float rate = sampleStream.rate * (1.f / REAL_FS);
	const uint32_t from = sampleSource_from(s, s->start), to = sampleSource_to(from);
	const float part = (float)(to - from);
	if(!(gs->walked < part)) gs->walked = gs->walked < 2.f * part ? gs->walked - part : 0.f;
	if(gs->walked < 0.f) gs->walked = gs->walked + part >= 0.f ? gs->walked + part : 0.f;
	GrainPlan p;
	p.place = from + (uint32_t)gs->walked;
	if(p.place >= to) p.place = to - 1;
	s->frame = p.place;
	sampleStream_windowAround(p.place, from, to, &p.from, &p.to);

	//a hit or a new start outside of the window: the card fills it from there on. The old grains make room
	const uint32_t end = sampleStream.numFrames;
	const float need = 4.f * GRAIN_BLOCK * step + 4.f;
	const uint8_t lost = p.place < w->from || p.place >= w->to;
	if(lost && !gs->leaving && !gs->opening)
	{
		gs->opening = GRAIN_OPENING_JUMP;
		gs->leaving = GRAIN_LEAVE_BLOCKS;
		gs->tail = 0.f;
	}
	gs->place = (float)p.place;
	if(gs->opening)
		gs->wait = 0.f;

	//(63: it stays)
	const float speed = (s->grain[GRAIN_SPEED] * 127.f - 63.f) * (1.f / 64.f);
	p.walk = fabsf(speed) < 0.5f / 64.f ? 0.f : speed * rate;
	p.step = step;
	p.length = sampleGrains_length(s->grain[GRAIN_SIZE]) * (0.001f * REAL_FS);
	//near the end of the file the first grain begins before the place
	const float span = (p.length < GRAIN_FIRST_LENGTH ? p.length : GRAIN_FIRST_LENGTH) * (step + fabsf(p.walk)) + 8.f;
	const float earliest = (float)(p.to - p.from) > span ? (float)p.to - span : (float)p.from;
	const uint8_t ready = !lost && (w->to == end ? (float)w->from <= earliest || w->from <= p.from : (float)(w->to - p.place) > need);
	if(!gs->leaving && (ready || !gs->opening))
	{
		const float overlap = sampleGrains_overlap(s->grain[GRAIN_DENSITY]);
		const float gap = p.length / overlap;
		const float spread = s->grain[GRAIN_SPREAD];
		//the more alike the grains are, the more they add up
		const float unlike = spread + s->grain[GRAIN_PITCH];
		p.level = (GRAIN_LEVEL / 32768.f) * powf(overlap < 1.f ? 1.f : overlap, -0.75f + 0.25f * (unlike > 1.f ? 1.f : unlike));
		if(right)	//(as loud as in mono, where the panning takes 3 dB off)
			p.level *= 0.7071f;
		p.width = s->grain[GRAIN_WIDTH];
		if(gs->wait > gap)
			gs->wait = gap;
		while(gs->wait < GRAIN_BLOCK)
		{
			grains_start(s, &p, (uint8_t)gs->wait, 0);
			const float next = gap * (1.f + 0.6f * spread * grains_random(gs));
			gs->wait += next < GRAIN_MIN_GAP ? GRAIN_MIN_GAP : next;
		}
		gs->wait -= GRAIN_BLOCK;
		gs->walked += p.walk * GRAIN_BLOCK;

		//the tail goes on where the cloud was, as long as the window reaches there and there are grains left
		if(gs->tail > 0.f && (gs->oldPlace < (float)p.from || gs->oldPlace >= (float)p.to))
			gs->tail = 0.f;
		if(gs->tail > 0.f)
		{
			GrainPlan old = p;
			old.place = (uint32_t)gs->oldPlace;
			old.level *= gs->tail;
			if(gs->oldWait > gap)
				gs->oldWait = gap;
			while(gs->oldWait < GRAIN_BLOCK)
			{
				grains_start(s, &old, (uint8_t)gs->oldWait, 1);
				const float next = gap * (1.f + 0.6f * spread * grains_random(gs));
				gs->oldWait += next < GRAIN_MIN_GAP ? GRAIN_MIN_GAP : next;
			}
			gs->oldWait -= GRAIN_BLOCK;
			gs->oldPlace += p.walk * GRAIN_BLOCK;
			gs->tail -= gs->tailStep;
		}
		grains_limit(gs, p.length);
	}

	//(a fade of all of them together, also if the place comes back meanwhile)
	const float fadeFrom = gs->leaving ? gs->leaving * (1.f / GRAIN_LEAVE_BLOCKS) : 1.f;
	const uint8_t isLast = gs->leaving == 1;
	uint8_t num = 0;
	for(SampleGrain* g=gs->grain;g<&gs->grain[SAMPLE_GRAINS_MAX];g++)
	{
		if(!g->active)
			continue;
		//the window has moved on, or the card is late: the frames of this block are still there (sampleStream_task waits for it)
		const float left2 = (1.f - g->x) / g->dx;
		const uint32_t ahead = g->at + (uint32_t)((left2 < 2*GRAIN_BLOCK ? left2 : 2*GRAIN_BLOCK) * g->step) + 1;
		const uint8_t late = ahead > w->to;
		const uint8_t fade = g->at < w->from || late;
		if(late)
			sampleStream_stats.gaps++;
		if(right)
			grains_play(g, fade, left, right, 1);
		else
			grains_play(g, fade, left, NULL, 0);
		if(isLast)
			g->active = 0;
		num += g->active;
	}
	if(gs->leaving)
	{
		float gain = fadeFrom;
		for(uint32_t i=0;i<GRAIN_BLOCK;i++)
		{
			gain -= 1.f / (GRAIN_LEAVE_BLOCKS * GRAIN_BLOCK);
			left[i] *= gain;
			if(right)
				right[i] *= gain;
		}
		gs->leaving--;
	}
	if(s->grain[GRAIN_TAIL] > 0.f)
	{
		const float most = gs->volume >= 1.f ? 1.f : gs->volume * GRAIN_HEADROOM > 1.f ? 1.f / gs->volume : GRAIN_HEADROOM;
		const float toMost = 1.f / most, level = most * (1.f / GRAIN_HEADROOM);
		for(uint32_t i=0;i<GRAIN_BLOCK;i++)
		{
			left[i] = grains_round(left[i], level, toMost);
			if(right)
				right[i] = grains_round(right[i], level, toMost);
		}
	}
	s->numGrains = num;
}
