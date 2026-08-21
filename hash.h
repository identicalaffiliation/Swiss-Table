#ifndef HASH_H
#define HASH_H

#define SMALL_BITS 0x7F
#define TABLE_SIZE 1024

#include <stdint.h>

uint32_t hashInt(int key);
uint8_t getSecondPartOfHash(uint32_t hash);
uint32_t getFirstPartOfHash(uint32_t hash);


#endif