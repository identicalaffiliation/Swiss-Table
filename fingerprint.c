#include "fingerprint.h"

uint8_t getMask(uint8x8_t result) {
  // get mask with 0 and 1 where 1 flag that slog is there and his position by right side.
  uint8_t mask = 0;
  for (unsigned short i = 0; i < 8; ++i) {
    if (result[i]) {
      mask |= (1 << i);
    }
  }
  return mask;
}

uint8_t validateSlotsWithMask(const uint8_t controlBytes[8], uint8_t secondPartOfHash) {
  // load all bytes from control to arm neon (simd type) register for vector operations.
  // we must check all slots vector operations.
  uint8x8_t values = vld1_u8(controlBytes);
  // formirate a target vector of second part of hash: 0x1010101 | 001 - second part of hash (simple).
  // next point - comparation of A X B vectors.
  uint8x8_t target = vdup_n_u8(secondPartOfHash);

  // result vector of comparation
  // 0x00 - false for element1 && element2, 0xFF - true for element1 && element2.
  uint8x8_t result = vceq_u8(values, target);

  return getMask(result);
}

uint8_t getEmptySlots(const uint8_t controlBytes[8]) {
  uint8x8_t values = vld1_u8(controlBytes);
  uint8x8_t emptyVector = vdup_n_u8(EMPTY);
  uint8x8_t result = vceq_u8(values, emptyVector);
  return getMask(result);
}