//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELD_LENGTH 50

typedef struct {
  char name[MAX_FIELD_LENGTH];
  char address[MAX_FIELD_LENGTH];
  char phone[MAX_FIELD_LENGTH];
} Record;

Record records[MAX_RECORDS];

int num_records = 0;

void add_record(char *name, char *address, char *phone) {
  if (num_records == MAX_RECORDS) {
    printf("Error: Database is full!\n");
    return;
  }

  strcpy(records[num_records].name, name);
  strcpy(records[num_records].address, address);
  strcpy(records[num_records].phone, phone);

  num_records++;
}

void print_record(int index) {
  if (index < 0 || index >= num_records) {
    printf("Error: Invalid index!\n");
    return;
  }

  printf("Name: %s\n", records[index].name);
  printf("Address: %s\n", records[index].address);
  printf("Phone: %s\n", records[index].phone);
}

void print_all_records() {
  for (int i = 0; i < num_records; i++) {
    print_record(i);
    printf("\n");
  }
}

int main() {
  // Add some sample records
  add_record("John Doe", "123 Main Street", "555-1212");
  add_record("Jane Smith", "456 Elm Street", "555-1213");
  add_record("Bill Jones", "789 Oak Street", "555-1214");

  // Print all records
  print_all_records();

  return 0;
}