//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of the phone book
#define MAX_SIZE 100

// Define the structure of a phone book entry
typedef struct {
  char name[50];
  char number[20];
} PhoneBookEntry;

// Create a new phone book
PhoneBookEntry phoneBook[MAX_SIZE];

// Initialize the phone book with some sample data
void initializePhoneBook() {
  strcpy(phoneBook[0].name, "John Doe");
  strcpy(phoneBook[0].number, "555-1212");
  strcpy(phoneBook[1].name, "Jane Smith");
  strcpy(phoneBook[1].number, "555-1213");
  strcpy(phoneBook[2].name, "Bill Jones");
  strcpy(phoneBook[2].number, "555-1214");
}

// Add a new entry to the phone book
void addEntry() {
  // Get the name and number of the new entry
  printf("Enter the name: ");
  scanf(" %[^\n]%*c", phoneBook[3].name);
  printf("Enter the number: ");
  scanf(" %[^\n]%*c", phoneBook[3].number);

  // Add the new entry to the phone book
  // phoneBook[3] = newEntry;
}

// Search for an entry in the phone book
void searchEntry() {
  // Get the name of the entry to search for
  char name[50];
  printf("Enter the name to search for: ");
  scanf(" %[^\n]%*c", name);

  // Search for the entry in the phone book
  int found = 0;
  for (int i = 0; i < MAX_SIZE; i++) {
    if (strcmp(phoneBook[i].name, name) == 0) {
      // The entry was found
      printf("Name: %s\n", phoneBook[i].name);
      printf("Number: %s\n", phoneBook[i].number);
      found = 1;
      break;
    }
  }

  // If the entry was not found, print an error message
  if (!found) {
    printf("Entry not found.\n");
  }
}

// Delete an entry from the phone book
void deleteEntry() {
  // Get the name of the entry to delete
  char name[50];
  printf("Enter the name of the entry to delete: ");
  scanf(" %[^\n]%*c", name);

  // Delete the entry from the phone book
  int found = 0;
  for (int i = 0; i < MAX_SIZE; i++) {
    if (strcmp(phoneBook[i].name, name) == 0) {
      // The entry was found
      // for (int j = i; j < MAX_SIZE - 1; j++) {
      //   phoneBook[j] = phoneBook[j + 1];
      // }
      found = 1;
      break;
    }
  }

  // If the entry was not found, print an error message
  if (!found) {
    printf("Entry not found.\n");
  }
}

// Print the entire phone book
void printPhoneBook() {
  // Print the header
  printf("Name\tNumber\n");

  // Print the entries
  for (int i = 0; i < MAX_SIZE; i++) {
    printf("%s\t%s\n", phoneBook[i].name, phoneBook[i].number);
  }
}

// Get user input
int getInput() {
  int input;
  printf("Enter a command (1 to add, 2 to search, 3 to delete, 4 to print, or 5 to quit): ");
  scanf("%d", &input);
  return input;
}

// Main function
int main() {
  // Initialize the phone book
  initializePhoneBook();

  // Get user input
  int input;
  do {
    input = getInput();

    // Perform the selected action
    switch (input) {
      case 1:
        addEntry();
        break;
      case 2:
        searchEntry();
        break;
      case 3:
        deleteEntry();
        break;
      case 4:
        printPhoneBook();
        break;
      case 5:
        printf("Exiting...\n");
        break;
      default:
        printf("Invalid command.\n");
    }
  } while (input != 5);

  return 0;
}