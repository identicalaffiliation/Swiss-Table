#ifndef FINGERPRINT_H
#define FINGERPRINT_H

#include <stdint.h>

uint8_t validateSlotsWithMask(const uint8_t controlBytes[8], uint8_t secondPartOfHash);

#endif