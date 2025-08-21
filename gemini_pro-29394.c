//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the structure of a record in the database
typedef struct {
  int id;
  char name[50];
  char address[100];
  int age;
} record;

// Define the database as an array of records
record database[MAX_RECORDS];

// Initialize the database with some sample data
void initialize_database() {
  for (int i = 0; i < MAX_RECORDS; i++) {
    database[i].id = i + 1;
    sprintf(database[i].name, "Name %d", i + 1);
    sprintf(database[i].address, "Address %d", i + 1);
    database[i].age = i + 1;
  }
}

// Print the database to the console
void print_database() {
  for (int i = 0; i < MAX_RECORDS; i++) {
    printf("Record %d:\n", i + 1);
    printf("  ID: %d\n", database[i].id);
    printf("  Name: %s\n", database[i].name);
    printf("  Address: %s\n", database[i].address);
    printf("  Age: %d\n", database[i].age);
    printf("\n");
  }
}

// Add a new record to the database
void add_record() {
  // Get the new record's data from the user
  int id;
  char name[50];
  char address[100];
  int age;

  printf("Enter the new record's ID: ");
  scanf("%d", &id);

  printf("Enter the new record's name: ");
  scanf("%s", name);

  printf("Enter the new record's address: ");
  scanf("%s", address);

  printf("Enter the new record's age: ");
  scanf("%d", &age);

  // Find the first empty slot in the database and add the new record to it
  for (int i = 0; i < MAX_RECORDS; i++) {
    if (database[i].id == 0) {
      database[i].id = id;
      strcpy(database[i].name, name);
      strcpy(database[i].address, address);
      database[i].age = age;
      break;
    }
  }
}

// Delete a record from the database
void delete_record() {
  // Get the ID of the record to be deleted from the user
  int id;

  printf("Enter the ID of the record to be deleted: ");
  scanf("%d", &id);

  // Find the record with the specified ID and delete it
  for (int i = 0; i < MAX_RECORDS; i++) {
    if (database[i].id == id) {
      database[i].id = 0;
      strcpy(database[i].name, "");
      strcpy(database[i].address, "");
      database[i].age = 0;
      break;
    }
  }
}

// Search for a record in the database
void search_record() {
  // Get the name of the record to be searched for from the user
  char name[50];

  printf("Enter the name of the record to be searched for: ");
  scanf("%s", name);

  // Find the record with the specified name and print it to the console
  for (int i = 0; i < MAX_RECORDS; i++) {
    if (strcmp(database[i].name, name) == 0) {
      printf("Record found:\n");
      printf("  ID: %d\n", database[i].id);
      printf("  Name: %s\n", database[i].name);
      printf("  Address: %s\n", database[i].address);
      printf("  Age: %d\n", database[i].age);
      printf("\n");
      break;
    }
  }
}

// Get a menu selection from the user
int get_menu_selection() {
  int selection;

  printf("\nPlease select an option:\n");
  printf("1. Print the database\n");
  printf("2. Add a new record\n");
  printf("3. Delete a record\n");
  printf("4. Search for a record\n");
  printf("5. Quit\n");
  printf("\nYour selection: ");
  scanf("%d", &selection);

  return selection;
}

// Main function
int main() {
  // Initialize the database
  initialize_database();

  // Print the database
  print_database();

  // Get a menu selection from the user
  int selection = get_menu_selection();

  // While the user does not select "Quit", perform the selected operation
  while (selection != 5) {
    switch (selection) {
      case 1:
        print_database();
        break;
      case 2:
        add_record();
        break;
      case 3:
        delete_record();
        break;
      case 4:
        search_record();
        break;
      default:
        printf("Invalid selection. Please select a valid option.\n");
    }

    // Get a menu selection from the user
    selection = get_menu_selection();
  }

  return 0;
}