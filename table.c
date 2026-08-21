#include "table.h"
#include "hash.h"
#include "fingerprint.h"

void createTable(SwissTable *table) {
  for (uint8_t i = 0; i < TABLE_SIZE; ++i) {
    Group* group = &table->groups[i];
    for (uint8_t j = 0; j < GROUP_SIZE; ++j) {
      group->controlBytes[j] = EMPTY;
    }
  }
}

int find(SwissTable* table, int key) {
  uint32_t hash = hashInt(key);
  uint8_t controlByte = getSecondPartOfHash(hash);
  uint32_t hashedKey = getFirstPartOfHash(hash);
  for (uint8_t i = 0; i < TABLE_SIZE; ++i) {
    Group* group = &table->groups[(hashedKey + i) % TABLE_SIZE];
    
    uint8_t mask = validateSlotsWithMask(
      group->controlBytes,
      controlByte
    );
    
    while (mask != 0) {
      int slot = __builtin_ctz(mask);
      if (group->slots[slot].key == key) {
        return group->slots[slot].value;
      }

      mask &= mask - 1;
    }
  }
}

void insert(SwissTable* table, int key, int value) {
  uint32_t hash = hashInt(key);
  uint8_t controlByte = getSecondPartOfHash(hash);
  uint32_t hashedKey = getFirstPartOfHash(hash);
}