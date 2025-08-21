//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the structure of a record
typedef struct {
  int id;
  char name[50];
  int age;
} record;

// Define the database
record database[MAX_RECORDS];

// Define the current number of records in the database
int num_records = 0;

// Function to insert a new record into the database
void insert_record(record new_record) {
  // Check if the database is full
  if (num_records >= MAX_RECORDS) {
    printf("Error: Database is full.\n");
    return;
  }

  // Add the new record to the database
  database[num_records] = new_record;

  // Increment the number of records in the database
  num_records++;
}

// Function to search for a record in the database by ID
record* search_record_by_id(int id) {
  // Iterate over the records in the database
  for (int i = 0; i < num_records; i++) {
    // Check if the record's ID matches the given ID
    if (database[i].id == id) {
      // Return the record
      return &database[i];
    }
  }

  // Return NULL if the record was not found
  return NULL;
}

// Function to delete a record from the database by ID
void delete_record_by_id(int id) {
  // Find the record in the database
  record* record_to_delete = search_record_by_id(id);

  // Check if the record was found
  if (record_to_delete == NULL) {
    printf("Error: Record not found.\n");
    return;
  }

  // Shift the records after the record to delete to the left
  for (int i = record_to_delete - database; i < num_records - 1; i++) {
    database[i] = database[i + 1];
  }

  // Decrement the number of records in the database
  num_records--;
}

// Function to print the database
void print_database() {
  // Iterate over the records in the database
  for (int i = 0; i < num_records; i++) {
    // Print the record
    printf("Record %d:\n", i + 1);
    printf("  ID: %d\n", database[i].id);
    printf("  Name: %s\n", database[i].name);
    printf("  Age: %d\n", database[i].age);
  }
}

// Main function
int main() {
  // Create some records
  record record1 = {1, "John Doe", 30};
  record record2 = {2, "Jane Doe", 25};
  record record3 = {3, "John Smith", 40};

  // Insert the records into the database
  insert_record(record1);
  insert_record(record2);
  insert_record(record3);

  // Print the database
  print_database();

  // Search for a record by ID
  record* record4 = search_record_by_id(2);

  // Print the record
  printf("Record found:\n");
  printf("  ID: %d\n", record4->id);
  printf("  Name: %s\n", record4->name);
  printf("  Age: %d\n", record4->age);

  // Delete the record
  delete_record_by_id(2);

  // Print the database
  print_database();

  return 0;
}