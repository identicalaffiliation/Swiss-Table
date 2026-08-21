#include "table.h"
#include "hash.h"
#include "fingerprint.h"

void createTable(SwissTable *table) {
  for (size_t i = 0; i < TABLE_SIZE; ++i) {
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
  for (size_t i = 0; i < TABLE_SIZE; ++i) {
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

  return -1;
}

void insert(SwissTable* table, int key, int value) {
  uint32_t hash = hashInt(key);
  uint8_t controlByte = getSecondPartOfHash(hash);
  uint32_t hashedKey = getFirstPartOfHash(hash);
  for (size_t i = 0; i < TABLE_SIZE; ++i) {
    Group* group = &table->groups[(hashedKey + i) % TABLE_SIZE];
    uint8_t mask = validateSlotsWithMask(group->controlBytes, controlByte);
    while (mask != 0) {
      int slot = __builtin_ctz(mask);
      if (group->slots[slot].key == key) {
        group->slots[slot].value = value;
        return;
      }

      mask &= mask - 1;
    }

    uint8_t emptyMask = getEmptySlots(group->controlBytes);
    if (emptyMask != 0) {
      int slot = __builtin_ctz(emptyMask);
      group->controlBytes[slot] = controlByte;
      group->slots[slot].key = key;
      group->slots[slot].value = value;
      return;
    }
  }

  printf("table is full\n");
}