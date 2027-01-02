/*
 * SampleStream.c
 *
 * Copyright (C) 2026 OLXR2+boris contributors
 * SPDX-License-Identifier: GPL-3.0-only
 *
 * This file is part of the LXR firmware. It is licensed under the GNU General
 * Public License version 3, with the additional permission and terms in
 * NOTICE.md. See LICENSE and NOTICE.md in the root of the repository.
 */
#include "Soundengine/SampleStream.h"
#include "Soundengine/DSPAudio/VoiceSlot.h"
#include "Soundengine/Soundengine.h"
#include "Soundengine/config.h"
#include "fatfs.h"
#include <string.h>

#define FOLDER				"/streams"
#define FOLDER_LEVELS		7			//deeper ones aren't listed
#define READ_MAX			8			//sectors per read
#define KEEP_ORDER()	__asm volatile("" ::: "memory")	//of writes, for the audio interrupt
#define READ_MIN			4
#define READ_TIMEOUT_MS		500
#define SETTLE_MS			50			//a number that nothing plays yet is loaded when it has been the same this long
#define MAX_FRAGMENTS		32
#define HOLD_SECTORS		8			//a pass up to this size can be repeated from the ring

extern SD_HandleTypeDef hsd1;

SampleStream sampleStream;
//(DTCM: the DMA gets there and it isn't cached)
INDTCMZ SampleStreamMemory sampleStream_memory __attribute__((aligned(32)));
volatile SampleStreamStats sampleStream_stats = { .lowest = SAMPLE_RING_SECTORS };

static uint8_t stream_error;			//enum WavError

static WavName stream_names[NUM_SAMPLES];

typedef struct
{
	WavName name;
	uint8_t number;			//0: unused
	uint8_t parent;			//its number
} StreamFolder;
static StreamFolder stream_folders[SAMPLE_FOLDERS];

//where the file is on the card: FatFs' cluster link map (length and first cluster of each fragment)
static DWORD stream_map[2 + 2*MAX_FRAGMENTS];
static uint32_t stream_firstSector;		//of the file: the one with the first frame

static uint32_t stream_next;			//the sector to read next
static uint32_t stream_end;				//the one behind the pass that is being read
static uint8_t stream_reading;			//sectors of the running read, 0: none
static uint32_t stream_readGeneration;
static uint32_t stream_readStart;		//cycle counter
static uint32_t stream_readTick;
static volatile uint8_t stream_done;	//set by the interrupt
//a read for the window: the frames it brings
typedef struct
{
	uint8_t isRead;				//0: the running read is for the ring
	uint8_t isBehind;			//the frames come behind those that are there, else in front of them
	uint8_t blocks;				//SampleSource.blocks at its start
	uint32_t from, to;
	uint32_t offset;			//of the first one in the landing zone
} WindowRead;
static WindowRead stream_window;

//------------------------------------------------------------------------------------
void sampleStream_resetStats(void)
{
	sampleStream_stats.waitPeakUs = 0;
	sampleStream_stats.lowest = SAMPLE_RING_SECTORS;
	sampleStream_stats.gaps = 0;
	sampleStream_stats.errors = 0;
}
//------------------------------------------------------------------------------------
uint8_t sampleStream_slot(void)
{
	uint8_t slot = 0;
	while(slot < NUM_VOICE_SLOTS && voiceSlots[slot].engine != ENGINE_STREAM)
		slot++;
	return slot;
}
static SampleSource* stream_source(void)
{
	const uint8_t slot = sampleStream_slot();
	return slot < NUM_VOICE_SLOTS ? &voiceSlots[slot].u.shard.e.sample : NULL;
}
uint8_t sampleStream_isPlaying(void)
{
	const SampleSource* s = stream_source();
	return s && s->playing;
}
//------------------------------------------------------------------------------------
uint32_t sampleStream_sector(const uint32_t frame)
{
	return (sampleStream.firstByte + frame * sampleStream.sampleBytes * sampleStream.channels) / SAMPLE_SECTOR;
}
static uint32_t stream_passEnd(const SamplePass* pass)
{
	return (sampleStream.firstByte + pass->to * sampleStream.sampleBytes * sampleStream.channels + SAMPLE_SECTOR - 1) / SAMPLE_SECTOR;
}
SamplePass sampleStream_pass(const uint32_t from, const uint32_t to, const uint32_t sector, const uint32_t base)
{
	SamplePass pass = { .from = from, .to = to, .sector = sector, .base = base, .repeats = 1 };
	if(stream_passEnd(&pass) - sampleStream_sector(from) <= HOLD_SECTORS)
		pass.repeats += sampleStream.least / (to - from);
	return pass;
}
//------------------------------------------------------------------------------------
static const StreamFolder* stream_findFolder(const uint8_t number)
{
	for(uint32_t i=0;i<SAMPLE_FOLDERS && number;i++)
	{
		if(stream_folders[i].number == number)
			return &stream_folders[i];
	}
	return NULL;
}
uint8_t sampleStream_folderExists(const uint8_t folder)
{
	return folder == 0 || stream_findFolder(folder) != NULL;
}
uint8_t sampleStream_parentFolder(const uint8_t folder)
{
	const StreamFolder* f = stream_findFolder(folder);
	return f ? f->parent : 0;
}
uint8_t sampleStream_subFolder(const uint8_t folder, uint8_t place)
{
	const StreamFolder* last = NULL;
	for(;;place--)
	{
		//the next name behind the last one
		const StreamFolder* next = NULL;
		for(uint32_t i=0;i<SAMPLE_FOLDERS;i++)
		{
			const StreamFolder* f = &stream_folders[i];
			if(f->number && f->parent == folder && (!last || memcmp(f->name, last->name, WAV_NAME_LEN) > 0)
					&& (!next || memcmp(f->name, next->name, WAV_NAME_LEN) < 0))
				next = f;
		}
		if(!next || place == 0)
			return next ? next->number : 0;
		last = next;
	}
}
void sampleStream_folderName(const uint8_t folder, char* buf)
{
	const StreamFolder* f = stream_findFolder(folder);
	if(folder == 0)
		strcpy(buf, &FOLDER[1]);
	else
		wavFile_text(f ? f->name : "", WAV_OK, buf);
}
//returns how many levels it is below "streams"
static uint8_t stream_path(const uint8_t folder, char* path)
{
	const StreamFolder* f = stream_findFolder(folder);
	if(!f)
	{
		strcpy(path, FOLDER);
		return 0;
	}
	const uint8_t level = stream_path(f->parent, path) + 1;
	strcat(path, "/");
	strncat(path, f->name, WAV_NAME_LEN);
	return level;
}
uint8_t sampleStream_listFiles(const uint8_t folder, WavName* names)
{
	if(!sampleStream_folderExists(folder))
	{
		memset(names, 0, NUM_SAMPLES * sizeof(WavName));
		return 0;
	}
	char path[WAV_PATH_LEN];
	stream_path(folder, path);
	return wavFile_scan(path, names);
}
//a number from the path, the next free one if another folder has it
static uint8_t stream_folderNumber(const uint8_t parent, const WavName name)
{
	uint32_t hash = 2166136261u + parent;
	for(uint8_t i=0;i<WAV_NAME_LEN;i++)
		hash = (hash ^ (uint8_t)name[i]) * 16777619u;
	uint8_t number = (uint8_t)((hash ^ hash >> 16) % 127 + 1);
	while(stream_findFolder(number))
		number = number % 127 + 1;
	return number;
}
static void stream_scanFolders(void)
{
	memset(stream_folders, 0, sizeof(stream_folders));
	uint32_t num = 0;
	//each folder adds those in it to the end of the list
	for(uint32_t next=0;next<=num;next++)
	{
		const uint8_t parent = next ? stream_folders[next-1].number : 0;
		char path[WAV_PATH_LEN];
		DIR dir;
		FILINFO info;
		if(stream_path(parent, path) >= FOLDER_LEVELS || f_opendir(&dir, path) != FR_OK)
			continue;
		while(num < SAMPLE_FOLDERS && f_readdir(&dir, &info) == FR_OK && info.fname[0])
		{
			if(!(info.fattrib & AM_DIR) || (info.fattrib & (AM_HID | AM_SYS)) || info.fname[0] == '.')
				continue;
			StreamFolder f = { .parent = parent };
			for(uint8_t i=0;i<WAV_NAME_LEN && info.fname[i];i++)
				f.name[i] = info.fname[i];
			f.number = stream_folderNumber(parent, f.name);
			stream_folders[num++] = f;
		}
		f_closedir(&dir);
	}
}
//the files of the folder the voice wants
static void stream_changeFolder(SampleSource* s)
{
	s->loaded = SAMPLE_NONE;
	const uint8_t folder = s->folder;
	sampleStream_listFiles(folder, stream_names);
	s->failed = SAMPLE_NONE;
	sampleStream.folder = folder;
}
void sampleStream_scan(void)
{
	stream_scanFolders();
	SampleSource* s = stream_source();
	if(s)
		stream_changeFolder(s);
	else
	{
		sampleStream_listFiles(0, stream_names);
		sampleStream.folder = 0;
	}
}
//empty, it begins with this frame. (The interrupt never sees more than is there)
static void stream_openWindow(const uint32_t frame)
{
	sampleStream.window.to = 0;
	sampleStream.window.from = frame;
	sampleStream.window.to = frame;
}
WavName* sampleStream_lend(void)
{
	sampleStream_yieldCard();
	SampleSource* s = stream_source();
	if(s)
	{
		sampleSource_rest(s);
		s->loaded = SAMPLE_NONE;
	}
	stream_openWindow(0);
	return stream_names;
}
//------------------------------------------------------------------------------------
void sampleStream_windowAround(const uint32_t place, const uint32_t partFrom, const uint32_t partTo, uint32_t* from, uint32_t* to)
{
	const uint32_t numFrames = sampleStream.numFrames;
	//a part that fits stays there as a whole
	const uint32_t size = partTo - partFrom;
	uint32_t before = SAMPLE_WINDOW_BEFORE, start = place;
	if(size < SAMPLE_WINDOW_WANTED / 8 * 7)
	{
		start = partFrom;
		before = (SAMPLE_WINDOW_WANTED - size) / 2;
		if(before > SAMPLE_WINDOW_BEFORE)
			before = SAMPLE_WINDOW_BEFORE;
	}
	start = start > before ? start - before : 0;
	const uint32_t last = numFrames > SAMPLE_WINDOW_WANTED ? numFrames - SAMPLE_WINDOW_WANTED : 0;
	*from = start < last ? start : last;
	*to = numFrames - *from < SAMPLE_WINDOW_WANTED ? numFrames : *from + SAMPLE_WINDOW_WANTED;
}
//------------------------------------------------------------------------------------
void sampleStream_name(const uint8_t number, char* buf)
{
	const SampleSource* s = stream_source();
	if(number >= NUM_SAMPLES)
		strcpy(buf, "---");
	else
		wavFile_text(stream_names[number], s && s->failed == number ? stream_error : WAV_OK, buf);
}
//------------------------------------------------------------------------------------
static uint8_t stream_loadOpened(SampleSource* s)
{
	SDFile.cltbl = stream_map;
	stream_map[0] = sizeof(stream_map) / sizeof(stream_map[0]);
	const FRESULT res = f_lseek(&SDFile, CREATE_LINKMAP);
	if(res != FR_OK)
		return res == FR_NOT_ENOUGH_CORE ? WAV_FRAGMENTS : WAV_READ;
	WavFormat format;
	const uint8_t error = wavFile_parse(&format, 0);
	if(error)
		return error;
	sampleStream.numFrames = format.numFrames;
	sampleStream.channels = format.channels;
	sampleStream.sampleBytes = format.sampleBytes;
	sampleStream.isBig = format.isBig;
	sampleStream.rate = format.rate;
	stream_firstSector = format.position / SAMPLE_SECTOR;
	sampleStream.firstByte = format.position % SAMPLE_SECTOR;
	const uint32_t bytes = sampleStream.numFrames * sampleStream.sampleBytes * sampleStream.channels;
	sampleStream.numSectors = (sampleStream.firstByte + bytes + SAMPLE_SECTOR - 1) / SAMPLE_SECTOR;
	//the start of the part
	if(s->isGrains)
		return WAV_OK;		//sampleStream_task fills the window
	const uint32_t from = sampleSource_from(s, s->waiting ? s->wantedStart : s->start);
	const uint32_t sector = sampleStream_sector(from);
	UINT num;
	if(f_lseek(&SDFile, (stream_firstSector + sector) * SAMPLE_SECTOR) != FR_OK || f_read(&SDFile, s->m.head, sizeof(s->m.head), &num) != FR_OK)
		return WAV_READ;
	if(num < sizeof(s->m.head) && num < sampleStream.firstByte + bytes - sector * SAMPLE_SECTOR)
		return WAV_READ;
	sampleStream.headFrame = from;
	sampleStream.headSector = sector;
	sampleStream.headSectors = SAMPLE_HEAD_SECTORS;
	return WAV_OK;
}
static void stream_load(SampleSource* s, const uint8_t number)
{
	s->loaded = SAMPLE_NONE;
	sampleStream.headFrame = SAMPLE_WHOLE;
	stream_openWindow(0);
	uint8_t error = WAV_NO_FILE;
	if(stream_names[number][0])
	{
		//many short reads: the audio goes on in its interrupt
		const uint8_t bg = soundengine_backgroundAudioBegin();
		char path[WAV_PATH_LEN];
		stream_path(sampleStream.folder, path);
		if(wavFile_open(path, stream_names[number]))
		{
			error = stream_loadOpened(s);
			f_close(&SDFile);
		}
		soundengine_backgroundAudioEnd(bg);
	}
	//(the interrupt may see each of these at once)
	if(!error)
		sampleSource_aim(s, s->isGrains ? 0 : sampleStream.headFrame);
	stream_error = error;
	if(error)
		s->failed = number;
	else
	{
		s->failed = SAMPLE_NONE;
		s->loaded = number;
	}
}
//------------------------------------------------------------------------------------
void BSP_SD_ReadCpltCallback(void)
{
	stream_done = 1;
}
//a read that has ended (card pulled out, error) leaves none of its interrupts to FatFs' polled access, which waits
//for the same flags
static void stream_endRead(void)
{
	__HAL_SD_DISABLE_IT(&hsd1, SDMMC_IT_DATAEND | SDMMC_IT_DCRCFAIL | SDMMC_IT_DTIMEOUT | SDMMC_IT_RXOVERR);
	__HAL_SD_CLEAR_FLAG(&hsd1, SDMMC_STATIC_DATA_FLAGS);
	stream_reading = 0;
}
//8 bit, mu-law: the other way is in SampleGrains.c
static inline uint8_t stream_compress(const int32_t x)
{
	uint32_t size = (uint32_t)(x < 0 ? -x : x) + 132;
	if(size > 32767)
		size = 32767;
	const uint32_t exponent = 24 - __CLZ(size);		//0..7
	return (uint8_t)~((x < 0 ? 128 : 0) | exponent << 4 | (size >> (exponent + 3) & 15));
}
static inline int32_t stream_value(const uint8_t* p, const uint8_t sampleBytes, const uint8_t isBig)
{
	if(!isBig)
		p += sampleBytes - 2;
	return (int16_t)(isBig ? p[0] << 8 | p[1] : p[1] << 8 | p[0]);
}
static void stream_writeWindow(uint32_t frame, const uint8_t x)
{
	frame %= SAMPLE_WINDOW_FRAMES;
	sampleStream_window[frame] = x;
	if(frame < SAMPLE_WINDOW_MIRROR)
		sampleStream_window[SAMPLE_WINDOW_FRAMES + frame] = x;
}
//the frames have landed: into the window
static void stream_fillWindow(void)
{
	const uint8_t channels = sampleStream.channels, bytes = sampleStream.sampleBytes, isBig = sampleStream.isBig;
	const uint8_t* p = &sampleStream_memory.grains.landing[stream_window.offset];
	for(uint32_t i=stream_window.from;i<stream_window.to;i++)
	{
		int32_t x = stream_value(p, bytes, isBig);
		if(channels == 2)
			x = (x + stream_value(p + bytes, bytes, isBig)) / 2;
		stream_writeWindow(i, stream_compress(x));
		p += channels * bytes;
	}
	KEEP_ORDER();	//(for the audio interrupt)
	if(stream_window.isBehind)
		sampleStream.window.to = stream_window.to;
	else
		sampleStream.window.from = stream_window.from;
}
//looks after the running read
static void stream_poll(const uint8_t drop)
{
	if(!stream_reading)
		return;
	if(hsd1.State != HAL_SD_STATE_READY || (stream_done && HAL_SD_GetCardState(&hsd1) != HAL_SD_CARD_TRANSFER))
	{
		if(HAL_GetTick() - stream_readTick < READ_TIMEOUT_MS && BSP_SD_IsDetected() == SD_PRESENT)
			return;
		HAL_SD_Abort(&hsd1);
		stream_done = 0;
	}
	const uint8_t ok = stream_done && hsd1.ErrorCode == HAL_SD_ERROR_NONE;
	const uint32_t us = (DWT->CYCCNT - stream_readStart) / (SystemCoreClock / 1000000);
	if(us > sampleStream_stats.waitPeakUs)
		sampleStream_stats.waitPeakUs = us;
	if(ok && stream_window.isRead && !drop)
	{
		//the grains that were in the way fade out during a block
		const SampleSource* s = stream_source();
		if(s && s->isGrains && s->numGrains && s->blocks == stream_window.blocks && HAL_GetTick() - stream_readTick < READ_TIMEOUT_MS)
		{
			stream_readStart = DWT->CYCCNT;		//(not the card's time)
			return;
		}
	}
	const uint8_t num = stream_reading;
	stream_endRead();
	if(!ok)
		sampleStream_stats.errors++;	//the same again
	else if(stream_window.isRead)
	{
		if(!drop)
			stream_fillWindow();
	}
	else if(stream_readGeneration == sampleStream.ready)
	{
		sampleStream.written += num;
		stream_next += num;
	}
}
//the sector on the card, and how many follow it there
static uint32_t stream_address(const uint32_t sector, uint32_t* run)
{
	const uint32_t size = SDFatFS.csize;
	const uint32_t inFile = stream_firstSector + sector;
	uint32_t cluster = inFile / size;
	const DWORD* map = &stream_map[1];
	while(map[0] && cluster >= map[0])
	{
		cluster -= map[0];
		map += 2;
	}
	*run = map[0] ? (map[0] - cluster) * size - inFile % size : 0;
	return SDFatFS.database + (map[1] + cluster - 2) * size + inFile % size;
}
static void stream_read(uint8_t* to, const uint32_t address, const uint32_t num)
{
	stream_done = 0;
	stream_readStart = DWT->CYCCNT;
	stream_readTick = HAL_GetTick();
	if(HAL_SD_ReadBlocks_DMA(&hsd1, to, address, num) != HAL_OK)
	{
		sampleStream_stats.errors++;
		HAL_SD_Abort(&hsd1);
		stream_endRead();
		return;
	}
	stream_reading = (uint8_t)num;
}
//starts the next read if there is something to read
static void stream_start(SampleSource* s)
{
	if(SDFatFS.fs_type == 0)		//it is being mounted
		return;
	const uint32_t generation = sampleStream.generation;
	if(sampleStream.ready != generation)
	{
		sampleStream.written = 0;
		sampleStream.numPasses = 0;
		stream_next = sampleStream.first.sector;
		stream_end = stream_passEnd(&sampleStream.first);
		sampleStream.ready = generation;
	}
	const uint32_t written = sampleStream.written;
	const uint32_t used = written - sampleStream.consumed;
	if(used > SAMPLE_RING_SECTORS - READ_MIN)	//(or the voice has just started over)
		return;
	if(stream_next >= stream_end)
	{
		if(!sampleStream.loop)
			return;
		//the next pass begins where the start is now
		const uint32_t from = sampleSource_from(s, s->start);
		SamplePass* const pass = &sampleStream.passes[sampleStream.numPasses % SAMPLE_PASSES];
		*pass = sampleStream_pass(from, sampleSource_to(from), sampleStream_sector(from), written);
		stream_next = pass->sector;
		stream_end = stream_passEnd(pass);
		sampleStream.numPasses++;
	}
	uint32_t num = SAMPLE_RING_SECTORS - used, run;
	const uint32_t place = written % SAMPLE_RING_SECTORS;
	const uint32_t address = stream_address(stream_next, &run);
	const uint32_t most = used < READ_MIN ? READ_MIN : READ_MAX;	//nearly empty (a hit): something soon
	if(num > most) num = most;
	if(num > SAMPLE_RING_SECTORS - place) num = SAMPLE_RING_SECTORS - place;
	if(num > stream_end - stream_next) num = stream_end - stream_next;
	if(num > run) num = run;
	if(num == 0)
		return;
	stream_readGeneration = generation;
	stream_window.isRead = 0;
	stream_read(&sampleStream_ring[place * SAMPLE_SECTOR], address, num);
}
//------------------------------------------------------------------------------------
//the next read for the window, if it lacks something around the place
static void stream_startWindow(SampleSource* s)
{
	if(SDFatFS.fs_type == 0)
		return;
	SampleWindow* const w = &sampleStream.window;
	const uint32_t partFrom = sampleSource_from(s, s->start), partTo = sampleSource_to(partFrom);
	const uint32_t place = s->playing ? s->frame : partFrom;
	uint32_t from, to;
	sampleStream_windowAround(place, partFrom, partTo, &from, &to);
	if(w->from == w->to || place < w->from || place > w->to)
	{
		//somewhere else: from the place on, when the old grains are silent
		if(s->numGrains)
			return;
		stream_openWindow(place);
	}
	//which side is further behind. Not for a few frames, except at the ends of the file
	const uint32_t size = sampleStream.sampleBytes * sampleStream.channels;
	const uint32_t most = SAMPLE_LANDING * SAMPLE_SECTOR / size;
	const uint32_t behind = w->to < to ? to - w->to : 0, before = w->from > from ? w->from - from : 0;
	const uint8_t lacksBehind = behind >= most / 2 || (behind && to == sampleStream.numFrames);
	const uint8_t lacksBefore = before >= most / 2 || (before && from == 0);
	if(!lacksBehind && !lacksBefore)
		return;
	const uint8_t isBehind = lacksBehind && (!lacksBefore || (w->to - place) * 2 <= (place - w->from) * 3);

	//the sectors with the next frames on this side
	WindowRead r = { .isRead = 1, .isBehind = isBehind, .blocks = s->blocks };
	uint32_t first, num = SAMPLE_LANDING, run, address;
	if(isBehind)
	{
		first = sampleStream_sector(w->to);
		if(num > sampleStream.numSectors - first)
			num = sampleStream.numSectors - first;
		address = stream_address(first, &run);
		if(num > run)
			num = run;
	}
	else
	{
		const uint32_t last = (sampleStream.firstByte + w->from * size - 1) / SAMPLE_SECTOR;
		first = last + 1 > num ? last + 1 - num : 0;
		//(those at the end, if the file goes on elsewhere on the card in between)
		while(address = stream_address(first, &run), run && run < last + 1 - first)
			first += run;
		num = last + 1 - first;
	}
	if(run == 0)
		return;
	//the frames that are in there as a whole
	const uint32_t start = first * SAMPLE_SECTOR, end = start + num * SAMPLE_SECTOR;
	r.from = isBehind ? w->to : start <= sampleStream.firstByte ? 0 : (start - sampleStream.firstByte + size - 1) / size;
	r.to = isBehind ? (end - sampleStream.firstByte) / size : w->from;
	if(r.to > sampleStream.numFrames)
		r.to = sampleStream.numFrames;
	uint8_t torn = 0;
	if(r.to <= r.from)
	{
		//one frame on both sides of a gap: it gets the value of its neighbour
		if(isBehind) r.to = r.from + 1;
		else r.from = r.to - 1;
		torn = 1;
	}
	//the other end gives way before the new ones overwrite it
	if(isBehind && r.to - w->from > SAMPLE_WINDOW_FRAMES)
		w->from = r.to - SAMPLE_WINDOW_FRAMES;
	else if(!isBehind && w->to - r.from > SAMPLE_WINDOW_FRAMES)
		w->to = r.from + SAMPLE_WINDOW_FRAMES;
	if(torn)
	{
		const uint32_t neighbour = isBehind ? r.from - 1 : r.to;
		const uint8_t isThere = neighbour >= w->from && neighbour < w->to;
		stream_writeWindow(r.from, isThere ? sampleStream_window[neighbour % SAMPLE_WINDOW_FRAMES] : 0xff);
		KEEP_ORDER();
		if(isBehind) w->to = r.to;
		else w->from = r.from;
		return;
	}
	r.offset = sampleStream.firstByte + r.from * size - start;
	stream_window = r;
	stream_read(sampleStream_memory.grains.landing, address, num);
}
//the voice's memory and that of the stream change their purpose, while nothing plays
static void stream_changeUse(SampleSource* s, const uint8_t toGrains)
{
	sampleStream.headFrame = SAMPLE_WHOLE;		//(the head has the same memory as the grains)
	stream_openWindow(0);
	if(toGrains)
	{
		sampleStream.usesDiffuser = 1;
		sampleGrains_init(s);
	}
	else if(s->loaded != SAMPLE_NONE)
		sampleSource_aim(s, sampleSource_from(s, s->start));
	s->isGrains = toGrains;
}
//------------------------------------------------------------------------------------
//a pass that came from the ring alone: its first sectors become the head, so the next hit there sounds at once
static void stream_keepHead(SampleSource* s)
{
	const SamplePass* const first = &sampleStream.first;
	if(sampleStream.ready != sampleStream.generation || first->from == sampleStream.headFrame || first->sector != sampleStream_sector(first->from))
		return;
	const uint32_t size = stream_passEnd(first) - first->sector;
	const uint32_t num = size < SAMPLE_HEAD_SECTORS ? size : SAMPLE_HEAD_SECTORS;
	const uint32_t written = sampleStream.written;
	if(written < num || written > SAMPLE_RING_SECTORS)	//not there yet, or overwritten
		return;
	sampleStream.headFrame = SAMPLE_WHOLE;
	memcpy(s->m.head, sampleStream_ring, num * SAMPLE_SECTOR);
	sampleStream.headSector = first->sector;
	sampleStream.headSectors = num;
	sampleStream.headFrame = first->from;
}
//------------------------------------------------------------------------------------
void sampleStream_yieldCard(void)
{
	while(stream_reading)
		stream_poll(1);
	SampleSource* s = stream_source();
	if(!s || s->isGrains || !s->playing || s->loaded == SAMPLE_NONE)
		return;
	for(uint8_t i=0;i<SAMPLE_RING_SECTORS/READ_MIN && BSP_SD_IsDetected() == SD_PRESENT;i++)
	{
		stream_start(s);
		if(!stream_reading)
			break;
		while(stream_reading)
			stream_poll(1);
	}
}
//------------------------------------------------------------------------------------
void sampleStream_task(void)
{
	static uint8_t lastNumber = SAMPLE_NONE;
	static uint32_t lastChange;

	stream_poll(0);
	SampleSource* s = stream_source();
	if(!stream_reading && !(s && s->isGrains))
		sampleStream.usesDiffuser = 0;
	if(BSP_SD_IsDetected() != SD_PRESENT)
	{
		//the list is made again when a card is mounted
		if(s && s->loaded != SAMPLE_NONE)
		{
			s->stop = 1;
			s->loaded = SAMPLE_NONE;
		}
		return;
	}
	if(!s || stream_reading)
		return;

	const uint8_t toGrains = s->loop == SAMPLE_LOOP_GRAINS;
	if(s->isGrains != toGrains && !s->playing)
		stream_changeUse(s, toGrains);
	const uint8_t waiting = s->waiting;
	if(s->folder != sampleStream.folder && (waiting || !s->playing))
	{
		const uint8_t bg = soundengine_backgroundAudioBegin();
		stream_changeFolder(s);
		soundengine_backgroundAudioEnd(bg);
		return;
	}
	const uint8_t number = waiting ? s->wanted : s->number;
	if(number != lastNumber)
	{
		lastNumber = number;
		lastChange = HAL_GetTick();
	}
	if(number < NUM_SAMPLES && number != s->loaded && number != s->failed && s->folder == sampleStream.folder)
	{
		if(waiting || (!s->playing && HAL_GetTick() - lastChange >= SETTLE_MS))
		{
			stream_load(s, number);
			return;
		}
	}
	if(s->loaded == SAMPLE_NONE)
		return;
	if(s->isGrains)
	{
		stream_startWindow(s);
		return;
	}
	stream_keepHead(s);
	//the start has been moved: get ready for the next hit there
	static uint32_t lastFrom, lastMove;
	const uint32_t from = sampleSource_from(s, s->start);
	if(from != lastFrom)
	{
		lastFrom = from;
		lastMove = HAL_GetTick();
	}
	if(!s->playing && !waiting && from != sampleStream.first.from && HAL_GetTick() - lastMove >= SETTLE_MS)
		sampleSource_aim(s, from);
	stream_start(s);
}
