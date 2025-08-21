//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: Ada Lovelace
// A unique C Phone Book example program in Ada Lovelace style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_NUM_LEN 10
#define MAX_PHONE_BOOK_SIZE 1000

// Structure to store a single entry in the phone book
typedef struct {
  char name[MAX_NAME_LEN];
  char number[MAX_NUM_LEN];
} PhoneBookEntry;

// Structure to store the phone book
typedef struct {
  int numEntries;
  PhoneBookEntry entries[MAX_PHONE_BOOK_SIZE];
} PhoneBook;

// Function to add a new entry to the phone book
void addEntry(PhoneBook *phoneBook, char *name, char *number) {
  // Check if the phone book is full
  if (phoneBook->numEntries >= MAX_PHONE_BOOK_SIZE) {
    printf("Phone book is full.\n");
    return;
  }

  // Add the new entry to the phone book
  strcpy(phoneBook->entries[phoneBook->numEntries].name, name);
  strcpy(phoneBook->entries[phoneBook->numEntries].number, number);
  phoneBook->numEntries++;
}

// Function to search for an entry in the phone book
PhoneBookEntry *searchEntry(PhoneBook *phoneBook, char *name) {
  // Loop through all entries in the phone book
  for (int i = 0; i < phoneBook->numEntries; i++) {
    // Check if the current entry matches the name
    if (strcmp(phoneBook->entries[i].name, name) == 0) {
      // Return a pointer to the matching entry
      return &phoneBook->entries[i];
    }
  }

  // Return NULL if no matching entry is found
  return NULL;
}

// Function to print all entries in the phone book
void printEntries(PhoneBook *phoneBook) {
  // Loop through all entries in the phone book
  for (int i = 0; i < phoneBook->numEntries; i++) {
    // Print the name and number of the current entry
    printf("%s: %s\n", phoneBook->entries[i].name, phoneBook->entries[i].number);
  }
}

// Function to remove an entry from the phone book
void removeEntry(PhoneBook *phoneBook, char *name) {
  // Find the index of the entry to be removed
  int index = -1;
  for (int i = 0; i < phoneBook->numEntries; i++) {
    if (strcmp(phoneBook->entries[i].name, name) == 0) {
      index = i;
      break;
    }
  }

  // If the entry is not found, return
  if (index == -1) {
    printf("Entry not found.\n");
    return;
  }

  // Remove the entry by shifting all entries after it to the left
  for (int i = index; i < phoneBook->numEntries - 1; i++) {
    phoneBook->entries[i] = phoneBook->entries[i + 1];
  }

  // Decrement the number of entries in the phone book
  phoneBook->numEntries--;
}

int main() {
  // Initialize the phone book
  PhoneBook phoneBook = {0};

  // Add some entries to the phone book
  addEntry(&phoneBook, "John", "555-1234");
  addEntry(&phoneBook, "Jane", "555-5678");
  addEntry(&phoneBook, "Bob", "555-9012");

  // Search for an entry in the phone book
  PhoneBookEntry *entry = searchEntry(&phoneBook, "Jane");
  if (entry != NULL) {
    printf("Found entry: %s: %s\n", entry->name, entry->number);
  } else {
    printf("Entry not found.\n");
  }

  // Remove an entry from the phone book
  removeEntry(&phoneBook, "John");

  // Print all entries in the phone book
  printEntries(&phoneBook);

  return 0;
}