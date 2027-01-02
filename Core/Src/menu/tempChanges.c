/*
 * tempChanges.c
 *
 * Copyright (C) 2026 OLXR2+boris contributors
 * SPDX-License-Identifier: GPL-3.0-only
 *
 * This file is part of the LXR firmware. It is licensed under the GNU General
 * Public License version 3, with the additional permission and terms in
 * NOTICE.md. See LICENSE and NOTICE.md in the root of the repository.
 */
#include "menu/tempChanges.h"
#include "menu/menu.h"
#include "Preset/PresetManager.h"
#include "Soundengine/Soundengine.h"
#include "Soundengine/MIDI/MidiParser.h"
#include <frontPanelParser_ui.h>
#include <string.h>

#define NUM_TEMP_PARAMS		(PAR_MIDI_NOTE7 + 1)		//no global settings behind the MIDI notes

static uint8_t temp_active;
static uint16_t temp_num;						//changed settings
static uint8_t temp_isChanged[(NUM_TEMP_PARAMS + 7) / 8];
static uint8_t temp_oldValue[NUM_TEMP_PARAMS];

//---------------------------------------------------
static uint8_t temp_isKitParam(const uint16_t par)
{
	return par < END_OF_SOUND_PARAMETERS || (par >= PAR_RVB_SEND && par <= PAR_FX_SPREAD);
}
//settings of the steps and tracks belong to the selected step or track, they are not temporary. Nor are the
//effect and the delay type: they change other settings
static uint8_t temp_isPossible(const uint16_t par)
{
	switch(par)
	{
	case PAR_FX_TYPE:
	case PAR_FX_DELAY_TYPE:
	case PAR_MORPH_KIT_DEST:
		return 0;
	case PAR_ROLL:
	case PAR_MORPH:
	case PAR_SHUFFLE:
	case PAR_DJ_FILTER:
	case PAR_DJ_RESO:
	case PAR_BPM:
	case PAR_MIDI_CHAN_1 ... PAR_MIDI_CHAN_6:	//on the mix page
	case PAR_MIDI_CHAN_7:
	case PAR_MIDI_NOTE1 ... PAR_MIDI_NOTE7:
		return 1;
	default:
		return temp_isKitParam(par);
	}
}
static uint8_t temp_isSet(const uint16_t par)
{
	return par < NUM_TEMP_PARAMS && (temp_isChanged[par / 8] >> (par % 8)) & 1;
}
//---------------------------------------------------
//to the sound engine, but not as a turned knob: that would be recorded as automation
static void temp_send(const uint16_t par)
{
	if(par >= PAR_VEL_DEST_1 && par <= PAR_VEL_DEST_6)
	{
		const uint8_t target = (uint8_t)modTargets[activeParameters[par]].param;
		frontPanel_sendData(CC_VELO_TARGET, (uint8_t)((target >> 7) | ((par - PAR_VEL_DEST_1) << 1)), target & 0x7f);
	}
	else if((par >= PAR_TARGET_LFO1 && par <= PAR_TARGET_LFO6) || (par >= PAR_VOICE_LFO1 && par <= PAR_VOICE_LFO6))
	{
		const uint8_t lfo = (uint8_t)(par >= PAR_TARGET_LFO1 && par <= PAR_TARGET_LFO6 ? par - PAR_TARGET_LFO1 : par - PAR_VOICE_LFO1);
		const uint8_t target = (uint8_t)modTargets[activeParameters[PAR_TARGET_LFO1 + lfo]].param;
		frontPanel_sendData(CC_LFO_TARGET, (uint8_t)((target >> 7) | (lfo << 1)), target & 0x7f);
	}
	else if(par < END_OF_SOUND_PARAMETERS)
	{
		const uint8_t morph = par >= PAR_AUDIO_OUT1 && par <= PAR_AUDIO_OUT6 ? 0 : activeParameters[PAR_MORPH];
		MidiMsg msg = {0};
		msg.status = par < 128 ? MIDI_CC : CC_2;
		msg.data1 = (uint8_t)(par < 128 ? (par + 1) & 0x7f : par - 128);	//(the offset is only in CC)
		msg.data2 = preset_getMorphValue(par, morph);
		midiParser_ccHandler(msg, 1, 0, 0.f);
	}
	else
		menu_parseGlobalParam(par, activeParameters[par]);
}
//---------------------------------------------------
void tempChanges_begin(void)
{
	temp_active = 1;
}
void tempChanges_end(void)
{
	tempChanges_undo();
	temp_active = 0;
}
//---------------------------------------------------
void tempChanges_remember(const uint16_t par)
{
	if(!temp_active || !temp_isPossible(par) || temp_isSet(par))
		return;
	temp_oldValue[par] = activeParameters[par];
	temp_isChanged[par / 8] |= (uint8_t)(1 << (par % 8));
	temp_num++;
	//the target changes with the voice of the LFO
	if(par >= PAR_VOICE_LFO1 && par <= PAR_VOICE_LFO6)
		tempChanges_remember((uint16_t)(PAR_TARGET_LFO1 + (par - PAR_VOICE_LFO1)));
}
void tempChanges_set(const uint16_t par, const uint8_t value)
{
	if(activeParameters[par] == value)
		return;
	tempChanges_remember(par);
	activeParameters[par] = value;
	temp_send(par);
}
//---------------------------------------------------
uint8_t tempChanges_any(void)
{
	return temp_num != 0;
}
void tempChanges_keep(void)
{
	memset(temp_isChanged, 0, sizeof(temp_isChanged));
	temp_num = 0;
}
//---------------------------------------------------
void tempChanges_forget(const uint16_t par)
{
	if(!temp_isSet(par))
		return;
	temp_isChanged[par / 8] &= (uint8_t)~(1 << (par % 8));
	temp_num--;
}
void tempChanges_forgetKit(void)
{
	for(uint16_t par=0;temp_num && par<NUM_TEMP_PARAMS;par++)
	{
		if(temp_isKitParam(par))
			tempChanges_forget(par);
	}
}
//---------------------------------------------------
void tempChanges_undoOne(const uint16_t par)
{
	if(!temp_isSet(par))
		return;
	tempChanges_forget(par);
	activeParameters[par] = temp_oldValue[par];
	temp_send(par);
}
void tempChanges_undo(void)
{
	if(temp_num == 0)
		return;
	//first all values: a target needs its voice, all sound settings need the morph value
	uint8_t send[sizeof(temp_isChanged)];
	memcpy(send, temp_isChanged, sizeof(send));
	for(uint16_t par=0;par<NUM_TEMP_PARAMS;par++)
	{
		if(temp_isSet(par))
			activeParameters[par] = temp_oldValue[par];
	}
	tempChanges_keep();
	uint8_t n = 0;
	for(uint16_t par=0;par<NUM_TEMP_PARAMS;par++)
	{
		if(!((send[par / 8] >> (par % 8)) & 1))
			continue;
		temp_send(par);
		//many settings must not hold up the audio
		if((++n & 7) == 0)
			soundengine_process();
	}
	preset_touchTimer(PRESET_KIT_TIMER);
	menu_setActiveVoice(menu_getActiveVoice());		//the LFO target group of the display
	menu_repaintAll();
}
