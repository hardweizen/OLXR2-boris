/*
 * engineMenu.c
 *
 * Copyright (C) 2026 tunefish.at
 * SPDX-License-Identifier: GPL-3.0-only
 *
 * This file is part of OpenElixir-02, based on the LXR firmware. It is
 * licensed under the GNU General Public License version 3, with the
 * additional permission and terms in NOTICE.md. See LICENSE and NOTICE.md in
 * the root of the repository.
 */

#include "menu/engineMenu.h"
#include "menu/menu.h"
#include "Preset/KitEngines.h"
#include "buttonHandler.h"
#include "ledHandler.h"
#include <stdio.h>
static uint8_t engineMenu_slot;
static uint8_t engineMenu_choice;

//---------------------------------------------------
void engineMenu_open(void)
{
	//voice 7 is the 2nd trigger of slot 6
	const uint8_t voice = menu_getActiveVoice();
	engineMenu_slot = voice < NUM_VOICE_SLOTS ? voice : NUM_VOICE_SLOTS-1;
	engineMenu_choice = kitEngines[engineMenu_slot];

	//like the load/save menu: own select mode (step buttons do nothing, no steps shown)
	buttonHandler_setMode(SELECT_MODE_ENGINE);
	led_clearAllBlinkLeds();
	led_clearSequencerLeds();
	menu_switchPage(ENGINE_PAGE);
	led_setBlinkLed(LED_STEP8, 1);	//the KIT button blinks while the menu is open
}
//---------------------------------------------------
//The number (1-6) of another voice that has the chosen engine, if only one at a time can: stream.
//For particle: the voice that plays grains. 0: free
static uint8_t engineMenu_otherVoice(void)
{
	if(engineMenu_choice == ENGINE_PARTICLE)
	{
		const uint8_t voice = kitEngines_grainVoice();
		return voice == engineMenu_slot+1 ? 0 : voice;	//(it loses them)
	}
	for(uint8_t slot=0;engineMenu_choice == ENGINE_STREAM && slot<NUM_VOICE_SLOTS;slot++)
	{
		if(slot != engineMenu_slot && kitEngines[slot] == ENGINE_STREAM)
			return (uint8_t)(slot+1);
	}
	return 0;
}
//---------------------------------------------------
void engineMenu_apply(void)
{
	if(!engineMenu_shown || engineMenu_otherVoice())
		return;
	kitEngines_assign(engineMenu_slot, engineMenu_choice);

	//on to the OSC page of the voice
	buttonHandler_setMode(SELECT_MODE_VOICE);
	led_clearAllBlinkLeds();
	led_setMode2(SELECT_MODE_VOICE);
	menu_openFirstPage(menu_getActiveVoice());
	led_setActiveSelectButton(menu_getSubPage());
}

//the engines in the order of the menu. Kits and MIDI use their numbers (enum VoiceEngine)
static const uint8_t engineMenu_order[] = { ENGINE_DRUM, ENGINE_SNARE, ENGINE_CYMBAL, ENGINE_HIHAT, ENGINE_STREAM, ENGINE_VA, ENGINE_SINE,
		ENGINE_FM, ENGINE_MODAL, ENGINE_STRING, ENGINE_PARTICLE, ENGINE_WAVETABLE, ENGINE_MIDI };
_Static_assert(sizeof(engineMenu_order) == NUM_ENGINES - 2, "all engines but ENGINE_REMOVED and ENGINE_RESERVED");
//---------------------------------------------------
void engineMenu_encoder(const int8_t inc)
{
	int16_t place = 0;
	for(uint8_t i=0;i<sizeof(engineMenu_order);i++)
	{
		if(engineMenu_order[i] == engineMenu_choice)
			place = i;
	}
	place += inc;
	if(place < 0)
		place = 0;
	else if(place >= (int16_t)sizeof(engineMenu_order))
		place = sizeof(engineMenu_order) - 1;
	engineMenu_choice = engineMenu_order[place];
	menu_repaintAll();
}
//---------------------------------------------------
void engineMenu_repaint(char lines[2][17])
{
	//voice 6 and 7 share the slot
	if(engineMenu_slot == NUM_VOICE_SLOTS-1)
		snprintf(lines[0], 17, "voice 6+7 engine");
	else
		snprintf(lines[0], 17, "voice %u engine", engineMenu_slot+1);
	const uint8_t otherVoice = engineMenu_otherVoice();
	if(otherVoice)
	{
		snprintf(lines[1], 17, engineMenu_choice == ENGINE_PARTICLE ? "[%s]grn v%u" : "[%s] on v%u", kitEngines_info[engineMenu_choice].name, otherVoice);
		return;
	}
	//"?" while the choice differs from the current engine
	snprintf(lines[1], 17, "[%s]%s", kitEngines_info[engineMenu_choice].name,
			engineMenu_choice == kitEngines[engineMenu_slot] ? "" : "?");
}
