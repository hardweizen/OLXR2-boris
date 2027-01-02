/*
 * StepCondition.h
 *
 * Condition of a step: in which passes of its track it plays, a:b = in pass a of every b.
 * 0 always, 1:2 2:2 1:3 2:3 3:3 1:4 2:4 3:4 4:4, then only while the performance effect "Fill" is held (FIL)
 * or not while it is (XFI). In memory as in the files: two steps in a byte, the first in the low half
 */
#ifndef STEPCONDITION_H_
#define STEPCONDITION_H_

#include <stdint.h>

#define STEP_CONDITION_FILL	10
#define STEP_CONDITION_NO_FILL	11
#define STEP_NUM_CONDITIONS	12		//(no more than 16)
#define STEP_NUM_PASSES		12		//all conditions repeat after this many
static inline uint8_t seq_validCondition(const uint8_t condition)
{
	return condition < STEP_NUM_CONDITIONS ? condition : 0;
}

//track: the conditions of its steps
static inline uint8_t seq_getCondition(const uint8_t* const track, const uint8_t step)
{
	return (track[step/2] >> (step%2*4)) & 0x0F;
}
static inline void seq_setCondition(uint8_t* const track, const uint8_t step, const uint8_t condition)
{
	track[step/2] = (uint8_t)(step%2 ? (track[step/2] & 0x0F) | condition << 4 : (track[step/2] & 0xF0) | condition);
}

#endif /* STEPCONDITION_H_ */
