//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the maximum length of a record
#define MAX_RECORD_LENGTH 100

// Define the structure of a record
typedef struct {
  char name[MAX_RECORD_LENGTH];
  int age;
  char address[MAX_RECORD_LENGTH];
} Record;

// Define the database
Record database[MAX_RECORDS];

// Initialize the database
void init_database() {
  for (int i = 0; i < MAX_RECORDS; i++) {
    strcpy(database[i].name, "");
    database[i].age = 0;
    strcpy(database[i].address, "");
  }
}

// Add a record to the database
void add_record(char *name, int age, char *address) {
  for (int i = 0; i < MAX_RECORDS; i++) {
    if (strcmp(database[i].name, "") == 0) {
      strcpy(database[i].name, name);
      database[i].age = age;
      strcpy(database[i].address, address);
      return;
    }
  }

  printf("Error: Database is full!\n");
}

// Delete a record from the database
void delete_record(char *name) {
  for (int i = 0; i < MAX_RECORDS; i++) {
    if (strcmp(database[i].name, name) == 0) {
      strcpy(database[i].name, "");
      database[i].age = 0;
      strcpy(database[i].address, "");
      return;
    }
  }

  printf("Error: Record not found!\n");
}

// Print the database
void print_database() {
  for (int i = 0; i < MAX_RECORDS; i++) {
    if (strcmp(database[i].name, "") != 0) {
      printf("%s, %d, %s\n", database[i].name, database[i].age, database[i].address);
    }
  }
}

// Main function
int main() {
  // Initialize the database
  init_database();

  // Add some records to the database
  add_record("John", 30, "123 Main Street");
  add_record("Mary", 25, "456 Elm Street");
  add_record("Bob", 40, "789 Oak Street");

  // Print the database
  printf("Database:\n");
  print_database();

  // Delete a record from the database
  delete_record("Bob");

  // Print the database
  printf("\nDatabase after deleting Bob:\n");
  print_database();

  return 0;
}