//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a name and phone number
#define MAX_NAME_LENGTH 32
#define MAX_PHONE_NUMBER_LENGTH 16

// Define the structure of a phone book entry
typedef struct {
  char name[MAX_NAME_LENGTH];
  char phoneNumber[MAX_PHONE_NUMBER_LENGTH];
} PhoneBookEntry;

// Define the maximum number of entries in the phone book
#define MAX_PHONE_BOOK_ENTRIES 100

// Create a phone book
PhoneBookEntry phoneBook[MAX_PHONE_BOOK_ENTRIES];

// Get the number of entries in the phone book
int getNumberOfEntries() {
  int count = 0;
  for (int i = 0; i < MAX_PHONE_BOOK_ENTRIES; i++) {
    if (phoneBook[i].name[0] != '\0') {
      count++;
    }
  }
  return count;
}

// Add an entry to the phone book
void addEntry(char *name, char *phoneNumber) {
  // Find the first empty entry in the phone book
  int emptyEntry = -1;
  for (int i = 0; i < MAX_PHONE_BOOK_ENTRIES; i++) {
    if (phoneBook[i].name[0] == '\0') {
      emptyEntry = i;
      break;
    }
  }

  // If there is no empty entry, print an error message
  if (emptyEntry == -1) {
    printf("Error: The phone book is full.\n");
    return;
  }

  // Copy the name and phone number into the empty entry
  strcpy(phoneBook[emptyEntry].name, name);
  strcpy(phoneBook[emptyEntry].phoneNumber, phoneNumber);
}

// Delete an entry from the phone book
void deleteEntry(char *name) {
  // Find the entry with the given name
  int entryIndex = -1;
  for (int i = 0; i < MAX_PHONE_BOOK_ENTRIES; i++) {
    if (strcmp(phoneBook[i].name, name) == 0) {
      entryIndex = i;
      break;
    }
  }

  // If there is no entry with the given name, print an error message
  if (entryIndex == -1) {
    printf("Error: The name %s was not found in the phone book.\n", name);
    return;
  }

  // Clear the entry
  memset(&phoneBook[entryIndex], 0, sizeof(PhoneBookEntry));
}

// Find an entry in the phone book
PhoneBookEntry* findEntry(char *name) {
  // Find the entry with the given name
  for (int i = 0; i < MAX_PHONE_BOOK_ENTRIES; i++) {
    if (strcmp(phoneBook[i].name, name) == 0) {
      return &phoneBook[i];
    }
  }

  // If there is no entry with the given name, return NULL
  return NULL;
}

// Print the phone book
void printPhoneBook() {
  printf("Phone Book:\n");
  for (int i = 0; i < MAX_PHONE_BOOK_ENTRIES; i++) {
    if (phoneBook[i].name[0] != '\0') {
      printf("%s: %s\n", phoneBook[i].name, phoneBook[i].phoneNumber);
    }
  }
}

// The main function
int main() {
  // Add some entries to the phone book
  addEntry("John Doe", "555-1212");
  addEntry("Jane Doe", "555-1213");
  addEntry("Bill Smith", "555-1214");
  addEntry("Alice Smith", "555-1215");

  // Print the phone book
  printPhoneBook();

  // Find an entry in the phone book
  PhoneBookEntry *entry = findEntry("John Doe");

  // If the entry was found, print it
  if (entry != NULL) {
    printf("Found entry for John Doe: %s\n", entry->phoneNumber);
  }

  // Delete an entry from the phone book
  deleteEntry("Bill Smith");

  // Print the phone book again
  printPhoneBook();

  return 0;
}