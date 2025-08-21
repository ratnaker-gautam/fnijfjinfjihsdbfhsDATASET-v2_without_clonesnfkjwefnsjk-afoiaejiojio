//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a database record
typedef struct {
  int id;
  char name[50];
  char email[50];
} record;

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the database
record database[MAX_RECORDS];

// Initialize the database with some sample data
void initialize_database() {
  for (int i = 0; i < MAX_RECORDS; i++) {
    database[i].id = i + 1;
    strcpy(database[i].name, "Name");
    strcpy(database[i].email, "name@example.com");
  }
}

// Print the database
void print_database() {
  printf("ID\tName\tEmail\n");
  for (int i = 0; i < MAX_RECORDS; i++) {
    printf("%d\t%s\t%s\n", database[i].id, database[i].name, database[i].email);
  }
}

// Add a new record to the database
void add_record(record new_record) {
  // Find the first empty slot in the database
  int i;
  for (i = 0; i < MAX_RECORDS; i++) {
    if (database[i].id == 0) {
      break;
    }
  }

  // If there is no empty slot, print an error message and return
  if (i == MAX_RECORDS) {
    printf("Error: Database is full.\n");
    return;
  }

  // Add the new record to the database
  database[i] = new_record;
}

// Delete a record from the database
void delete_record(int id) {
  // Find the record with the specified ID
  int i;
  for (i = 0; i < MAX_RECORDS; i++) {
    if (database[i].id == id) {
      break;
    }
  }

  // If the record is not found, print an error message and return
  if (i == MAX_RECORDS) {
    printf("Error: Record not found.\n");
    return;
  }

  // Delete the record from the database
  database[i].id = 0;
  strcpy(database[i].name, "");
  strcpy(database[i].email, "");
}

// Update a record in the database
void update_record(record updated_record) {
  // Find the record with the specified ID
  int i;
  for (i = 0; i < MAX_RECORDS; i++) {
    if (database[i].id == updated_record.id) {
      break;
    }
  }

  // If the record is not found, print an error message and return
  if (i == MAX_RECORDS) {
    printf("Error: Record not found.\n");
    return;
  }

  // Update the record in the database
  database[i] = updated_record;
}

// Main function
int main() {
  // Initialize the database
  initialize_database();

  // Print the database
  print_database();

  // Add a new record to the database
  record new_record;
  new_record.id = 101;
  strcpy(new_record.name, "New Name");
  strcpy(new_record.email, "new_name@example.com");
  add_record(new_record);

  // Print the database
  print_database();

  // Delete a record from the database
  delete_record(101);

  // Print the database
  print_database();

  // Update a record in the database
  record updated_record;
  updated_record.id = 1;
  strcpy(updated_record.name, "Updated Name");
  strcpy(updated_record.email, "updated_name@example.com");
  update_record(updated_record);

  // Print the database
  print_database();

  return 0;
}