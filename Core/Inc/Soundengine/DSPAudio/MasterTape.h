/*
 * MasterTape.h
 *
 * SPDX-License-Identifier: GPL-3.0-only
 *
 * This file is part of OpenElixir-02, based on the LXR firmware. It is
 * licensed under the GNU General Public License version 3, with the
 * additional permission and terms in NOTICE.md. See LICENSE and NOTICE.md in
 * the root of the repository.
 *
 * Tape on both outputs, between the master compressor and the EQ: saturation with drive and bias, and the
 * losses of a worn tape. Settings of the kit (MFX_TAPE_SAT ..., MasterFx.h). The stages and
 * controls follow the idea of Jatin Chowdhury's CHOW Tape Model, with a plain curve instead of its model of the
 * magnetic tape. A part at 0 takes no CPU time; with saturation and loss at 0, the
 * output is bit-identical to no tape.
 */
#ifndef MASTERTAPE_H_
#define MASTERTAPE_H_

#include <stdint.h>

/** works on the two interleaved stereo mix buffers of one block in place */
void masterTape_process(int32_t* mix, int32_t* mix2);

#endif /* MASTERTAPE_H_ */
