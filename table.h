#ifndef TABLE_H
#define TABLE_H

#define GROUP_SIZE 8
#define TABLE_SIZE 1024
#define EMPTY 0xFF

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

typedef struct slot {
  int key;
  int value;
} Slot;

typedef struct group
{
  uint8_t controlBytes[GROUP_SIZE];
  Slot slots[GROUP_SIZE];
} Group;

typedef struct table {
  Group groups[TABLE_SIZE];
} SwissTable;

void createTable(SwissTable* table);
void insert(SwissTable* table, int key, int value);
int find(SwissTable* table, int key);

#endif