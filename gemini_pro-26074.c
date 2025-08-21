//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100

// Define the database structure
typedef struct {
  char name[MAX_COLS];
  int age;
  char city[MAX_COLS];
} Person;

// Create a database
Person database[MAX_ROWS];

// Initialize the database
void init_database() {
  for (int i = 0; i < MAX_ROWS; i++) {
    strcpy(database[i].name, "");
    database[i].age = 0;
    strcpy(database[i].city, "");
  }
}

// Add a person to the database
void add_person(char *name, int age, char *city) {
  for (int i = 0; i < MAX_ROWS; i++) {
    if (strcmp(database[i].name, "") == 0) {
      strcpy(database[i].name, name);
      database[i].age = age;
      strcpy(database[i].city, city);
      break;
    }
  }
}

// Print the database
void print_database() {
  for (int i = 0; i < MAX_ROWS; i++) {
    if (strcmp(database[i].name, "") != 0) {
      printf("%s, %d, %s\n", database[i].name, database[i].age, database[i].city);
    }
  }
}

// Main function
int main() {
  // Initialize the database
  init_database();

  // Add some people to the database
  add_person("John", 30, "New York");
  add_person("Mary", 25, "London");
  add_person("Bob", 40, "Paris");

  // Print the database
  print_database();

  return 0;
}