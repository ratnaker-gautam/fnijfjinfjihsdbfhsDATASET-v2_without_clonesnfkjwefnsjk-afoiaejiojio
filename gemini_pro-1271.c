//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the database structure
typedef struct {
  int id;
  char name[50];
  int age;
  char address[100];
} Person;

// Define the database
Person database[100];

// Initialize the database
void initialize_database() {
  for (int i = 0; i < 100; i++) {
    database[i].id = 0;
    strcpy(database[i].name, "");
    database[i].age = 0;
    strcpy(database[i].address, "");
  }
}

// Add a person to the database
void add_person(Person person) {
  for (int i = 0; i < 100; i++) {
    if (database[i].id == 0) {
      database[i] = person;
      break;
    }
  }
}

// Delete a person from the database
void delete_person(int id) {
  for (int i = 0; i < 100; i++) {
    if (database[i].id == id) {
      database[i].id = 0;
      strcpy(database[i].name, "");
      database[i].age = 0;
      strcpy(database[i].address, "");
      break;
    }
  }
}

// Update a person in the database
void update_person(Person person) {
  for (int i = 0; i < 100; i++) {
    if (database[i].id == person.id) {
      database[i] = person;
      break;
    }
  }
}

// Get a person from the database
Person get_person(int id) {
  for (int i = 0; i < 100; i++) {
    if (database[i].id == id) {
      return database[i];
    }
  }
  return (Person){0, "", 0, ""};
}

// Print the database
void print_database() {
  for (int i = 0; i < 100; i++) {
    if (database[i].id != 0) {
      printf("ID: %d, Name: %s, Age: %d, Address: %s\n", database[i].id, database[i].name, database[i].age, database[i].address);
    }
  }
}

// Main function
int main() {
  // Initialize the database
  initialize_database();

  // Add some people to the database
  Person person1 = {1, "John Doe", 25, "123 Main Street"};
  Person person2 = {2, "Jane Doe", 30, "456 Elm Street"};
  Person person3 = {3, "John Smith", 35, "789 Oak Street"};
  add_person(person1);
  add_person(person2);
  add_person(person3);

  // Print the database
  printf("Initial database:\n");
  print_database();

  // Delete a person from the database
  delete_person(2);

  // Print the database
  printf("Database after deleting a person:\n");
  print_database();

  // Update a person in the database
  person1.age = 30;
  update_person(person1);

  // Print the database
  printf("Database after updating a person:\n");
  print_database();

  // Get a person from the database
  Person person = get_person(1);

  // Print the person
  printf("Person with ID 1:\n");
  printf("ID: %d, Name: %s, Age: %d, Address: %s\n", person.id, person.name, person.age, person.address);

  return 0;
}