/*
 * tempChanges.h
 *
 * Copyright (C) 2026 OLXR2+boris contributors
 * SPDX-License-Identifier: GPL-3.0-only
 *
 * This file is part of the LXR firmware. It is licensed under the GNU General
 * Public License version 3, with the additional permission and terms in
 * NOTICE.md. See LICENSE and NOTICE.md in the root of the repository.
 *
 * Temporary changes: while PERF is held, the settings changed with the knobs or the encoder keep their old
 * value here. Letting go brings it back, REC keeps the new one.
 */
#ifndef TEMPCHANGES_H_
#define TEMPCHANGES_H_

#include <stdint.h>

/** from now on changes are temporary */
void tempChanges_begin(void);
/** all old values back, changes are permanent again */
void tempChanges_end(void);
/** call before a setting is changed by hand: remembers its value the first time */
void tempChanges_remember(const uint16_t par);
/** a temporary change by the firmware itself (Control all): remembers the old value and tells the sound engine */
void tempChanges_set(const uint16_t par, const uint8_t value);
/** is there a changed setting? */
uint8_t tempChanges_any(void);
/** the changed settings stay. The next changes are temporary again */
void tempChanges_keep(void);
/** the old values back, now */
void tempChanges_undo(void);
void tempChanges_undoOne(const uint16_t par);
/** something else has set this setting (pattern change, RELOAD): its old value is no longer valid */
void tempChanges_forget(const uint16_t par);
/** the same for all settings of the kit */
void tempChanges_forgetKit(void);

#endif /* TEMPCHANGES_H_ */
