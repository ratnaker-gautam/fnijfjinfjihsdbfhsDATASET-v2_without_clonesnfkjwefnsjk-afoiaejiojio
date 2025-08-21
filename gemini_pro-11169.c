//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the maximum length of a record
#define MAX_RECORD_LENGTH 100

// Define the structure of a record
typedef struct {
  int id;
  char name[MAX_RECORD_LENGTH];
  char address[MAX_RECORD_LENGTH];
  char phone[MAX_RECORD_LENGTH];
} record;

// Define the database
record database[MAX_RECORDS];

// Initialize the database
void init_database() {
  for (int i = 0; i < MAX_RECORDS; i++) {
    database[i].id = 0;
    strcpy(database[i].name, "");
    strcpy(database[i].address, "");
    strcpy(database[i].phone, "");
  }
}

// Add a record to the database
void add_record(record *record) {
  for (int i = 0; i < MAX_RECORDS; i++) {
    if (database[i].id == 0) {
      database[i] = *record;
      break;
    }
  }
}

// Delete a record from the database
void delete_record(int id) {
  for (int i = 0; i < MAX_RECORDS; i++) {
    if (database[i].id == id) {
      database[i].id = 0;
      strcpy(database[i].name, "");
      strcpy(database[i].address, "");
      strcpy(database[i].phone, "");
      break;
    }
  }
}

// Update a record in the database
void update_record(record *record) {
  for (int i = 0; i < MAX_RECORDS; i++) {
    if (database[i].id == record->id) {
      database[i] = *record;
      break;
    }
  }
}

// Print the database
void print_database() {
  printf("ID\tName\tAddress\t\tPhone\n");
  printf("-----------------------------------------------------------------\n");
  for (int i = 0; i < MAX_RECORDS; i++) {
    if (database[i].id != 0) {
      printf("%d\t%s\t%s\t%s\n", database[i].id, database[i].name, database[i].address, database[i].phone);
    }
  }
}

// Main function
int main() {
  // Initialize the database
  init_database();

  // Add some records to the database
  record record1 = {1, "John Doe", "123 Main Street", "555-1212"};
  add_record(&record1);
  record record2 = {2, "Jane Doe", "456 Elm Street", "555-1213"};
  add_record(&record2);
  record record3 = {3, "John Smith", "789 Oak Street", "555-1214"};
  add_record(&record3);

  // Print the database
  print_database();

  // Delete a record from the database
  delete_record(2);

  // Update a record in the database
  record record4 = {1, "John Doe", "123 Main Street", "555-1215"};
  update_record(&record4);

  // Print the database
  print_database();

  return 0;
}