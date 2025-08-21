//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: light-weight
/*
 * A light-weight C database simulation program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 20
#define MAX_VAL_SIZE 20
#define MAX_RECORDS 100

typedef struct record {
  char key[MAX_KEY_SIZE];
  char val[MAX_VAL_SIZE];
} record_t;

record_t records[MAX_RECORDS];
int num_records = 0;

void print_records() {
  printf("Number of records: %d\n", num_records);
  for (int i = 0; i < num_records; i++) {
    printf("Record %d: %s = %s\n", i, records[i].key, records[i].val);
  }
}

void add_record(char *key, char *val) {
  if (num_records < MAX_RECORDS) {
    strcpy(records[num_records].key, key);
    strcpy(records[num_records].val, val);
    num_records++;
  } else {
    printf("Database is full, unable to add record.\n");
  }
}

void update_record(char *key, char *val) {
  int found = 0;
  for (int i = 0; i < num_records; i++) {
    if (strcmp(records[i].key, key) == 0) {
      strcpy(records[i].val, val);
      found = 1;
      break;
    }
  }
  if (!found) {
    printf("Record not found.\n");
  }
}

void delete_record(char *key) {
  int found = 0;
  for (int i = 0; i < num_records; i++) {
    if (strcmp(records[i].key, key) == 0) {
      for (int j = i; j < num_records - 1; j++) {
        records[j] = records[j + 1];
      }
      num_records--;
      found = 1;
      break;
    }
  }
  if (!found) {
    printf("Record not found.\n");
  }
}

int main() {
  add_record("name", "John");
  add_record("age", "30");
  add_record("city", "New York");
  print_records();

  update_record("name", "Jane");
  print_records();

  delete_record("age");
  print_records();

  return 0;
}