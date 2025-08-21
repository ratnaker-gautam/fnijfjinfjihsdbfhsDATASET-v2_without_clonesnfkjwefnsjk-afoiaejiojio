//Code Llama-13B DATASET v1.0 Category: Database Indexing System ; Style: minimalist
// database_indexing_system.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 100

typedef struct {
  char key[MAX_KEY_SIZE];
  char value[MAX_VALUE_SIZE];
} record;

record records[MAX_RECORDS];

int record_count = 0;

void print_records() {
  for (int i = 0; i < record_count; i++) {
    printf("Record %d: key = %s, value = %s\n", i, records[i].key, records[i].value);
  }
}

void insert_record(char* key, char* value) {
  if (record_count == MAX_RECORDS) {
    printf("Error: Maximum number of records reached\n");
    return;
  }
  strcpy(records[record_count].key, key);
  strcpy(records[record_count].value, value);
  record_count++;
}

void delete_record(char* key) {
  int record_index = -1;
  for (int i = 0; i < record_count; i++) {
    if (strcmp(records[i].key, key) == 0) {
      record_index = i;
      break;
    }
  }
  if (record_index == -1) {
    printf("Error: Record with key %s not found\n", key);
    return;
  }
  for (int i = record_index; i < record_count - 1; i++) {
    strcpy(records[i].key, records[i + 1].key);
    strcpy(records[i].value, records[i + 1].value);
  }
  record_count--;
}

void update_record(char* key, char* value) {
  int record_index = -1;
  for (int i = 0; i < record_count; i++) {
    if (strcmp(records[i].key, key) == 0) {
      record_index = i;
      break;
    }
  }
  if (record_index == -1) {
    printf("Error: Record with key %s not found\n", key);
    return;
  }
  strcpy(records[record_index].value, value);
}

int main() {
  insert_record("key1", "value1");
  insert_record("key2", "value2");
  insert_record("key3", "value3");
  insert_record("key4", "value4");
  insert_record("key5", "value5");
  print_records();
  delete_record("key3");
  print_records();
  update_record("key1", "new value1");
  print_records();
  return 0;
}