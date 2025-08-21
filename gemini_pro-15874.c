//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the structure of a record in the database
typedef struct {
  int id;
  char name[50];
  char description[200];
} record_t;

// Define the database itself
record_t database[MAX_RECORDS];

// Initialize the database with some sample data
void init_database() {
  strcpy(database[0].name, "Rusty's Water Purifier");
  strcpy(database[0].description, "A device that purifies contaminated water.");
  database[0].id = 1;

  strcpy(database[1].name, "Sarah's First Aid Kit");
  strcpy(database[1].description, "A collection of medical supplies.");
  database[1].id = 2;

  strcpy(database[2].name, "John's Shotgun");
  strcpy(database[2].description, "A weapon for self-defense.");
  database[2].id = 3;
}

// Print the contents of the database
void print_database() {
  for (int i = 0; i < MAX_RECORDS; i++) {
    if (database[i].id != 0) {
      printf("ID: %d\n", database[i].id);
      printf("Name: %s\n", database[i].name);
      printf("Description: %s\n\n", database[i].description);
    }
  }
}

// Add a new record to the database
void add_record(char *name, char *description) {
  // Find the first empty slot in the database
  int i = 0;
  while (database[i].id != 0 && i < MAX_RECORDS) {
    i++;
  }

  // If there is no empty slot, return an error
  if (i == MAX_RECORDS) {
    printf("Error: Database is full.\n");
    return;
  }

  // Add the new record to the database
  database[i].id = i + 1;
  strcpy(database[i].name, name);
  strcpy(database[i].description, description);

  // Print a success message
  printf("Record added successfully.\n");
}

// Delete a record from the database
void delete_record(int id) {
  // Find the record with the given ID
  int i = 0;
  while (database[i].id != id && i < MAX_RECORDS) {
    i++;
  }

  // If the record was not found, return an error
  if (i == MAX_RECORDS) {
    printf("Error: Record not found.\n");
    return;
  }

  // Delete the record
  database[i].id = 0;
  strcpy(database[i].name, "");
  strcpy(database[i].description, "");

  // Print a success message
  printf("Record deleted successfully.\n");
}

// Search the database for a record
void search_database(char *name) {
  // Find the record with the given name
  int i = 0;
  while (strcmp(database[i].name, name) != 0 && i < MAX_RECORDS) {
    i++;
  }

  // If the record was not found, return an error
  if (i == MAX_RECORDS) {
    printf("Error: Record not found.\n");
    return;
  }

  // Print the record
  printf("ID: %d\n", database[i].id);
  printf("Name: %s\n", database[i].name);
  printf("Description: %s\n", database[i].description);
}

// Main function
int main() {
  // Initialize the database
  init_database();

  // Print the database
  print_database();

  // Add a new record
  add_record("Dr. Smith's Medical Kit", "A collection of medical supplies.");

  // Print the database
  print_database();

  // Delete a record
  delete_record(2);

  // Print the database
  print_database();

  // Search the database
  search_database("Rusty's Water Purifier");

  return 0;
}