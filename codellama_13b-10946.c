//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: enthusiastic
// Example C Database Simulation Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the database structure
struct Database {
  int id;
  char name[256];
  int age;
  char email[256];
};

// Define the database
struct Database database[100];

// Function to add a record to the database
void addRecord(struct Database *db, int id, char *name, int age, char *email) {
  db->id = id;
  strcpy(db->name, name);
  db->age = age;
  strcpy(db->email, email);
}

// Function to display a record from the database
void displayRecord(struct Database *db) {
  printf("ID: %d\n", db->id);
  printf("Name: %s\n", db->name);
  printf("Age: %d\n", db->age);
  printf("Email: %s\n", db->email);
}

// Function to search for a record in the database
void searchRecord(struct Database *db, int id) {
  for (int i = 0; i < 100; i++) {
    if (db[i].id == id) {
      displayRecord(&db[i]);
      return;
    }
  }
  printf("Record not found.\n");
}

int main() {
  // Add records to the database
  addRecord(&database[0], 1, "John", 25, "john@example.com");
  addRecord(&database[1], 2, "Jane", 30, "jane@example.com");
  addRecord(&database[2], 3, "Bob", 40, "bob@example.com");

  // Search for a record in the database
  searchRecord(&database[0], 1);

  return 0;
}