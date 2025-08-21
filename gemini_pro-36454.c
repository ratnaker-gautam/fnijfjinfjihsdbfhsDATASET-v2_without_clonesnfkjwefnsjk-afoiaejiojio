//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_FIELD_LENGTH 50

typedef struct {
  int id;
  char name[MAX_FIELD_LENGTH];
  char address[MAX_FIELD_LENGTH];
  char phone[MAX_FIELD_LENGTH];
} record;

typedef struct {
  int field_index;
  int offset;
  int size;
} index_entry;

record records[MAX_RECORDS];
index_entry indexes[MAX_RECORDS];
int num_records = 0;
int num_indexes = 0;

void add_record(int id, char *name, char *address, char *phone) {
  records[num_records].id = id;
  strcpy(records[num_records].name, name);
  strcpy(records[num_records].address, address);
  strcpy(records[num_records].phone, phone);
  num_records++;
}

void add_index(int field_index, int offset, int size) {
  indexes[num_indexes].field_index = field_index;
  indexes[num_indexes].offset = offset;
  indexes[num_indexes].size = size;
  num_indexes++;
}

void print_record(int index) {
  printf("ID: %d\n", records[index].id);
  printf("Name: %s\n", records[index].name);
  printf("Address: %s\n", records[index].address);
  printf("Phone: %s\n", records[index].phone);
}

void print_index(int index) {
  printf("Field Index: %d\n", indexes[index].field_index);
  printf("Offset: %d\n", indexes[index].offset);
  printf("Size: %d\n", indexes[index].size);
}

int find_by_index(int field_index, char *value) {
  for (int i = 0; i < num_records; i++) {
    if (strcmp(value, records[i].name) == 0) {
      return i;
    }
  }
  return -1;
}

int main() {
  // Add some records to the database
  add_record(1, "John Doe", "123 Main Street", "555-1212");
  add_record(2, "Jane Doe", "456 Elm Street", "555-1213");
  add_record(3, "John Smith", "789 Oak Street", "555-1214");

  // Add an index to the database
  add_index(0, 0, sizeof(int));
  add_index(1, sizeof(int), sizeof(char) * MAX_FIELD_LENGTH);
  add_index(2, sizeof(int) + sizeof(char) * MAX_FIELD_LENGTH, sizeof(char) * MAX_FIELD_LENGTH);
  add_index(3, sizeof(int) + sizeof(char) * MAX_FIELD_LENGTH + sizeof(char) * MAX_FIELD_LENGTH, sizeof(char) * MAX_FIELD_LENGTH);

  // Find a record by index
  int index = find_by_index(1, "John Smith");
  if (index != -1) {
    print_record(index);
  } else {
    printf("Record not found.\n");
  }

  return 0;
}