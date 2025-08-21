//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELD_LENGTH 20

typedef struct {
  char name[MAX_FIELD_LENGTH];
  char address[MAX_FIELD_LENGTH];
  char phone[MAX_FIELD_LENGTH];
} record;

record database[MAX_RECORDS];
int num_records = 0;

void add_record(char *name, char *address, char *phone) {
  if (num_records == MAX_RECORDS) {
    printf("Database is full.\n");
    return;
  }

  strcpy(database[num_records].name, name);
  strcpy(database[num_records].address, address);
  strcpy(database[num_records].phone, phone);
  num_records++;
}

void print_record(int index) {
  if (index < 0 || index >= num_records) {
    printf("Invalid index.\n");
    return;
  }

  printf("Name: %s\n", database[index].name);
  printf("Address: %s\n", database[index].address);
  printf("Phone: %s\n", database[index].phone);
}

void print_all_records() {
  for (int i = 0; i < num_records; i++) {
    print_record(i);
    printf("\n");
  }
}

void delete_record(int index) {
  if (index < 0 || index >= num_records) {
    printf("Invalid index.\n");
    return;
  }

  for (int i = index; i < num_records - 1; i++) {
    database[i] = database[i + 1];
  }

  num_records--;
}

int main() {
  add_record("John Doe", "123 Main Street", "555-1212");
  add_record("Jane Doe", "456 Elm Street", "555-1213");
  add_record("John Smith", "789 Oak Street", "555-1214");

  print_all_records();

  delete_record(1);

  print_all_records();

  return 0;
}