//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_KEY_LENGTH 20

typedef struct {
  char key[MAX_KEY_LENGTH];
  char data[100];
} record;

record records[MAX_RECORDS];
int num_records = 0;

void add_record(char *key, char *data) {
  if (num_records == MAX_RECORDS) {
    printf("Error: database is full.\n");
    return;
  }

  strcpy(records[num_records].key, key);
  strcpy(records[num_records].data, data);
  num_records++;
}

int find_record(char *key) {
  for (int i = 0; i < num_records; i++) {
    if (strcmp(records[i].key, key) == 0) {
      return i;
    }
  }

  return -1;
}

void print_record(int index) {
  if (index == -1) {
    printf("Error: record not found.\n");
    return;
  }

  printf("Key: %s\n", records[index].key);
  printf("Data: %s\n", records[index].data);
}

int main() {
  add_record("John", "123 Main Street");
  add_record("Jane", "456 Elm Street");
  add_record("Mark", "789 Oak Street");

  int index = find_record("Mark");
  print_record(index);

  return 0;
}