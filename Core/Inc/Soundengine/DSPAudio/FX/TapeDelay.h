/*
 * TapeDelay.h: delay with the speed changes and the feedback of a tape machine
 *
 * Copyright (C) 2027 OLXR2+boris contributors
 * SPDX-License-Identifier: GPL-3.0-only
 *
 * This file is part of the LXR firmware. It is licensed under the GNU General
 * Public License version 3, with the additional permission and terms in
 * NOTICE.md. See LICENSE and NOTICE.md in the root of the repository.
 */

#ifndef TAPEDELAY_H_
#define TAPEDELAY_H_

#include <stdint.h>

#define TAPE_MAX_FEEDBACK	1.1f

/** sets the time (samples), the flutter and the saturation (0 - 1) it goes to. start: be there at once */
void TapeDelay_set(float samples, float flutter, float saturation, uint8_t start);
/** adds the echoes, without the dry signal, to out (channels 1: only the left one). in: stereo. Writes from write on into
 * FX_BUFFER. feedback 0 - TAPE_MAX_FEEDBACK, spread: how much later the head of the right side is, 0 - 1 */
void TapeDelay_process(const int16_t* in, int32_t* out, uint32_t size, uint8_t channels, uint32_t write, float feedback, float spread);

#endif /* TAPEDELAY_H_ */
