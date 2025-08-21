//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the structure of a record in the database
typedef struct {
  char name[50];
  int age;
  char location[50];
} record_t;

// Define the database as an array of records
record_t database[MAX_RECORDS];

// Define the current number of records in the database
int num_records = 0;

// Function to add a new record to the database
void add_record(char *name, int age, char *location) {
  // Check if the database is full
  if (num_records >= MAX_RECORDS) {
    printf("Error: The database is full.\n");
    return;
  }

  // Copy the new record into the database
  strcpy(database[num_records].name, name);
  database[num_records].age = age;
  strcpy(database[num_records].location, location);

  // Increment the number of records in the database
  num_records++;
}

// Function to search for a record in the database by name
record_t *search_record(char *name) {
  // Iterate over the records in the database
  for (int i = 0; i < num_records; i++) {
    // Check if the name of the record matches the search term
    if (strcmp(database[i].name, name) == 0) {
      // Return a pointer to the record
      return &database[i];
    }
  }

  // Return NULL if the record was not found
  return NULL;
}

// Function to print the contents of the database
void print_database() {
  // Iterate over the records in the database
  for (int i = 0; i < num_records; i++) {
    // Print the contents of the record
    printf("Name: %s\n", database[i].name);
    printf("Age: %d\n", database[i].age);
    printf("Location: %s\n\n", database[i].location);
  }
}

// Main function
int main() {
  // Add some records to the database
  add_record("John Doe", 30, "New York City");
  add_record("Jane Doe", 25, "Los Angeles");
  add_record("John Smith", 40, "San Francisco");

  // Search for a record in the database
  record_t *record = search_record("John Doe");

  // If the record was found, print its contents
  if (record != NULL) {
    printf("Found record:\n");
    printf("Name: %s\n", record->name);
    printf("Age: %d\n", record->age);
    printf("Location: %s\n", record->location);
  } else {
    printf("Record not found.\n");
  }

  // Print the contents of the database
  printf("\nDatabase contents:\n");
  print_database();

  return 0;
}