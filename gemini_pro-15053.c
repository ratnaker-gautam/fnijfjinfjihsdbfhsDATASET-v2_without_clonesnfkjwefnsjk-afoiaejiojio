//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: real-life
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
  char address[100];
} record;

// Define the database
record database[MAX_RECORDS];

// Initialize the database
int num_records = 0;

// Function to add a record to the database
void add_record(record *record) {
  // Check if the database is full
  if (num_records >= MAX_RECORDS) {
    printf("Error: Database is full.\n");
    return;
  }

  // Add the record to the database
  database[num_records++] = *record;
}

// Function to delete a record from the database
void delete_record(int id) {
  // Find the record with the specified ID
  int i;
  for (i = 0; i < num_records; i++) {
    if (database[i].id == id) {
      break;
    }
  }

  // Check if the record was found
  if (i == num_records) {
    printf("Error: Record not found.\n");
    return;
  }

  // Delete the record
  for (i; i < num_records - 1; i++) {
    database[i] = database[i + 1];
  }

  // Decrement the number of records in the database
  num_records--;
}

// Function to print the database
void print_database() {
  // Print the header
  printf("ID\tName\tAge\tAddress\n");

  // Print the records
  int i;
  for (i = 0; i < num_records; i++) {
    printf("%d\t%s\t%d\t%s\n", database[i].id, database[i].name, database[i].age, database[i].address);
  }
}

// Main function
int main() {
  // Add some records to the database
  record record1 = {1, "John Doe", 30, "123 Main Street"};
  add_record(&record1);

  record record2 = {2, "Jane Doe", 25, "456 Elm Street"};
  add_record(&record2);

  record record3 = {3, "John Smith", 40, "789 Oak Street"};
  add_record(&record3);

  // Print the database
  print_database();

  // Delete a record from the database
  delete_record(2);

  // Print the database again
  print_database();

  return 0;
}