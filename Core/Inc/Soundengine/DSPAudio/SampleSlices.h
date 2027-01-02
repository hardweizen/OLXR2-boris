/*
 * SampleSlices.h
 *
 * Copyright (C) 2026 OLXR2+boris contributors
 * SPDX-License-Identifier: GPL-3.0-only
 *
 * This file is part of the LXR firmware. It is licensed under the GNU General
 * Public License version 3, with the additional permission and terms in
 * NOTICE.md. See LICENSE and NOTICE.md in the root of the repository.
 *
 * Engine "stream": cuts the file at its strongest attacks ("lop" on t8, t16, t32). The main loop reads the
 * file once (SampleStream.c) and hands it over piece by piece.
 */
#ifndef SAMPLESLICES_H_
#define SAMPLESLICES_H_

#include <stdint.h>

#define SAMPLE_SLICES_MAX	32

/** another file (sampleStream): nothing is known about it */
void sampleSlices_reset(void);
/** the attacks are known */
uint8_t sampleSlices_isReady(void);
/** the sector of the file it needs next, returns 0 if it needs none: ready, or the file is too long or too short */
uint8_t sampleSlices_wants(uint32_t* sector);
void sampleSlices_feed(const uint8_t* data, const uint32_t numSectors);
/** the first frame of a slice (from 0 on) */
uint32_t sampleSlices_from(const uint8_t slice, const uint8_t numSlices);
/** the last frame + 1 of the slice that this frame is in */
uint32_t sampleSlices_to(const uint32_t frame, const uint8_t numSlices);

#endif /* SAMPLESLICES_H_ */
