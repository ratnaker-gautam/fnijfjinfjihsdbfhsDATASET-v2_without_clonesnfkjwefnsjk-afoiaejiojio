//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_INDEX_ENTRIES 1000

typedef struct {
  int id;
  char name[50];
  int age;
} record_t;

typedef struct {
  int id;
  int offset;
} index_entry_t;

int main() {
  // Create the database
  record_t records[MAX_RECORDS];
  index_entry_t index[MAX_INDEX_ENTRIES];

  // Populate the database
  for (int i = 0; i < MAX_RECORDS; i++) {
    records[i].id = i;
    sprintf(records[i].name, "Record %d", i);
    records[i].age = rand() % 100;
  }

  // Create the index
  for (int i = 0; i < MAX_INDEX_ENTRIES; i++) {
    index[i].id = records[i].id;
    index[i].offset = i * sizeof(record_t);
  }

  // Perform a query
  int id = 500;
  int offset = -1;
  for (int i = 0; i < MAX_INDEX_ENTRIES; i++) {
    if (index[i].id == id) {
      offset = index[i].offset;
      break;
    }
  }

  if (offset != -1) {
    record_t record = records[offset / sizeof(record_t)];
    printf("Record found: %d %s %d\n", record.id, record.name, record.age);
  } else {
    printf("Record not found.\n");
  }

  return 0;
}