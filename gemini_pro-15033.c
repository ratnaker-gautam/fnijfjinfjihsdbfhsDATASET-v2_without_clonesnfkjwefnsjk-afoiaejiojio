//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Create a custom data type for our database records
typedef struct {
  int id;
  char *name;
  char *email;
  char *phone_number;
} Record;

// Create a database of records
Record database[] = {
  { 1, "John Doe", "john.doe@example.com", "555-123-4567" },
  { 2, "Jane Smith", "jane.smith@example.com", "555-234-5678" },
  { 3, "Bob Jones", "bob.jones@example.com", "555-345-6789" },
};

// Get the number of records in the database
int num_records = sizeof(database) / sizeof(Record);

// Print the records in the database
void print_database() {
  for (int i = 0; i < num_records; i++) {
    printf("Record %d:\n", database[i].id);
    printf("  Name: %s\n", database[i].name);
    printf("  Email: %s\n", database[i].email);
    printf("  Phone number: %s\n\n", database[i].phone_number);
  }
}

// Add a new record to the database
void add_record(Record record) {
  // Check if the database is full
  if (num_records == sizeof(database) / sizeof(Record)) {
    printf("Error: Database is full.\n");
    return;
  }

  // Add the new record to the database
  database[num_records++] = record;
}

// Delete a record from the database
void delete_record(int id) {
  // Find the record to delete
  int index = -1;
  for (int i = 0; i < num_records; i++) {
    if (database[i].id == id) {
      index = i;
      break;
    }
  }

  // Check if the record was found
  if (index == -1) {
    printf("Error: Record not found.\n");
    return;
  }

  // Delete the record
  for (int i = index; i < num_records - 1; i++) {
    database[i] = database[i + 1];
  }

  // Decrement the number of records
  num_records--;
}

// Search for a record in the database
void search_record(char *name) {
  // Find the record
  int index = -1;
  for (int i = 0; i < num_records; i++) {
    if (strcmp(database[i].name, name) == 0) {
      index = i;
      break;
    }
  }

  // Check if the record was found
  if (index == -1) {
    printf("Error: Record not found.\n");
    return;
  }

  // Print the record
  printf("Record %d:\n", database[index].id);
  printf("  Name: %s\n", database[index].name);
  printf("  Email: %s\n", database[index].email);
  printf("  Phone number: %s\n\n", database[index].phone_number);
}

// Main function
int main() {
  // Print the database
  printf("Database:\n");
  print_database();

  // Add a new record
  Record new_record = { 4, "Alice Johnson", "alice.johnson@example.com", "555-456-7890" };
  add_record(new_record);

  // Print the database
  printf("Database after adding a new record:\n");
  print_database();

  // Delete a record
  delete_record(2);

  // Print the database
  printf("Database after deleting a record:\n");
  print_database();

  // Search for a record
  search_record("Bob Jones");

  return 0;
}