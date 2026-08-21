#include "hash.h"

// 32-bit bit-mixing hash function
uint32_t hashInt(int key) {
  uint32_t x = (uint32_t)key;
  x ^= x >> 16;
  x *= 0x7feb352d;
  x ^= x >> 15;
  x *= 0x846ca68b;
  x ^= x >> 16;
  return x;
}

uint8_t getSecondPartOfHash(uint32_t hash) {
  return hash & SMALL_BITS;
}

uint32_t getFirstPartOfHash(uint32_t hash) {
  return (hash >> 7) % TABLE_SIZE;
}