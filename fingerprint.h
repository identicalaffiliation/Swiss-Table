#ifndef FINGERPRINT_H
#define FINGERPRINT_H

#define EMPTY 0xFF

#include <stdint.h>
#include <stdint.h>
#include <arm_neon.h>

uint8_t validateSlotsWithMask(const uint8_t controlBytes[8], uint8_t secondPartOfHash);
uint8_t getEmptySlots(const uint8_t controlBytes[8]);

#endif