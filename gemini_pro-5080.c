//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: dynamic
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

// Initialize the database
int num_records = 0;

// Function to add a record to the database
void add_record(int id, char *name, int age) {
  // Check if the database is full
  if (num_records == MAX_RECORDS) {
    printf("Database is full!\n");
    return;
  }

  // Create a new record
  record new_record = {id, name, age};

  // Add the new record to the database
  database[num_records] = new_record;

  // Increment the number of records in the database
  num_records++;
}

// Function to delete a record from the database
void delete_record(int id) {
  // Find the record to delete
  int i;
  for (i = 0; i < num_records; i++) {
    if (database[i].id == id) {
      break;
    }
  }

  // Check if the record was found
  if (i == num_records) {
    printf("Record not found!\n");
    return;
  }

  // Delete the record
  for (i = i + 1; i < num_records; i++) {
    database[i - 1] = database[i];
  }

  // Decrement the number of records in the database
  num_records--;
}

// Function to print the database
void print_database() {
  // Print the header
  printf("ID\tName\tAge\n");

  // Print the records
  int i;
  for (i = 0; i < num_records; i++) {
    printf("%d\t%s\t%d\n", database[i].id, database[i].name, database[i].age);
  }
}

// Main function
int main() {
  // Add some records to the database
  add_record(1, "John Doe", 30);
  add_record(2, "Jane Doe", 25);
  add_record(3, "Peter Parker", 20);

  // Print the database
  print_database();

  // Delete a record from the database
  delete_record(2);

  // Print the database
  print_database();

  return 0;
}