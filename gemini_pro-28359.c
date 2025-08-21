//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the structure of a record
typedef struct {
  int id;
  char name[50];
  char email[50];
} Record;

// Define the database
Record database[MAX_RECORDS];

// Initialize the database
void initialize_database() {
  for (int i = 0; i < MAX_RECORDS; i++) {
    database[i].id = 0;
    strcpy(database[i].name, "");
    strcpy(database[i].email, "");
  }
}

// Insert a record into the database
void insert_record(int id, char *name, char *email) {
  // Find the first empty slot in the database
  int i;
  for (i = 0; i < MAX_RECORDS; i++) {
    if (database[i].id == 0) {
      break;
    }
  }

  // If there are no empty slots, print an error message
  if (i == MAX_RECORDS) {
    printf("Error: Database is full.\n");
    return;
  }

  // Insert the record into the database
  database[i].id = id;
  strcpy(database[i].name, name);
  strcpy(database[i].email, email);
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

  // If the record is not found, print an error message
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
void update_record(int id, char *name, char *email) {
  // Find the record with the specified ID
  int i;
  for (i = 0; i < MAX_RECORDS; i++) {
    if (database[i].id == id) {
      break;
    }
  }

  // If the record is not found, print an error message
  if (i == MAX_RECORDS) {
    printf("Error: Record not found.\n");
    return;
  }

  // Update the record in the database
  strcpy(database[i].name, name);
  strcpy(database[i].email, email);
}

// Print the database
void print_database() {
  // Print the header
  printf("ID\tName\tEmail\n");

  // Print the records
  for (int i = 0; i < MAX_RECORDS; i++) {
    if (database[i].id != 0) {
      printf("%d\t%s\t%s\n", database[i].id, database[i].name, database[i].email);
    }
  }
}

// Main function
int main() {
  // Initialize the database
  initialize_database();

  // Insert some records into the database
  insert_record(1, "John Doe", "john.doe@example.com");
  insert_record(2, "Jane Doe", "jane.doe@example.com");
  insert_record(3, "Bill Smith", "bill.smith@example.com");

  // Print the database
  print_database();

  // Delete a record from the database
  delete_record(2);

  // Print the database
  print_database();

  // Update a record in the database
  update_record(1, "John Smith", "john.smith@example.com");

  // Print the database
  print_database();

  return 0;
}