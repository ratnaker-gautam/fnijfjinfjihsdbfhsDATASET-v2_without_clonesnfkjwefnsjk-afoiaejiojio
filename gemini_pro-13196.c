//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the database structure
typedef struct {
  int id;
  char name[256];
  char address[256];
  char phone[256];
} Person;

// Define the database
Person database[100];

// Define the number of records in the database
int numRecords = 0;

// Function to add a record to the database
void addRecord(Person person) {
  // Check if the database is full
  if (numRecords >= 100) {
    printf("Error: Database is full.\n");
    return;
  }

  // Add the record to the database
  database[numRecords++] = person;
}

// Function to delete a record from the database
void deleteRecord(int id) {
  // Find the record in the database
  int i;
  for (i = 0; i < numRecords; i++) {
    if (database[i].id == id) {
      break;
    }
  }

  // Check if the record was found
  if (i == numRecords) {
    printf("Error: Record not found.\n");
    return;
  }

  // Delete the record from the database
  for (; i < numRecords - 1; i++) {
    database[i] = database[i + 1];
  }

  // Decrement the number of records in the database
  numRecords--;
}

// Function to find a record in the database
Person *findRecord(int id) {
  // Find the record in the database
  int i;
  for (i = 0; i < numRecords; i++) {
    if (database[i].id == id) {
      return &database[i];
    }
  }

  // Return NULL if the record was not found
  return NULL;
}

// Function to print the database
void printDatabase() {
  // Print the records in the database
  int i;
  for (i = 0; i < numRecords; i++) {
    printf("Record %d:\n", database[i].id);
    printf("  Name: %s\n", database[i].name);
    printf("  Address: %s\n", database[i].address);
    printf("  Phone: %s\n", database[i].phone);
  }
}

// Main function
int main() {
  // Add some records to the database
  Person person1 = {1, "John Doe", "123 Main Street", "555-1212"};
  addRecord(person1);
  Person person2 = {2, "Jane Doe", "456 Elm Street", "555-1213"};
  addRecord(person2);
  Person person3 = {3, "John Smith", "789 Oak Street", "555-1214"};
  addRecord(person3);

  // Print the database
  printDatabase();

  // Delete a record from the database
  deleteRecord(2);

  // Print the database
  printDatabase();

  // Find a record in the database
  Person *person = findRecord(1);
  if (person != NULL) {
    printf("Record found:\n");
    printf("  Name: %s\n", person->name);
    printf("  Address: %s\n", person->address);
    printf("  Phone: %s\n", person->phone);
  } else {
    printf("Record not found.\n");
  }

  return 0;
}