//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: automated
// C Phone Book Example Program

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Struct for a single entry in the phone book
typedef struct {
  char name[256];
  char phone[256];
} PhoneBookEntry;

// Struct for the entire phone book
typedef struct {
  PhoneBookEntry entries[100];
  int num_entries;
} PhoneBook;

// Function to add a new entry to the phone book
void addEntry(PhoneBook *phone_book, char *name, char *phone) {
  // Check if the phone book is full
  if (phone_book->num_entries == 100) {
    printf("Phone book is full\n");
    return;
  }

  // Add the new entry to the phone book
  PhoneBookEntry new_entry = {name, phone};
  phone_book->entries[phone_book->num_entries] = new_entry;
  phone_book->num_entries++;
}

// Function to search for an entry in the phone book
void searchEntry(PhoneBook *phone_book, char *name) {
  // Check if the phone book is empty
  if (phone_book->num_entries == 0) {
    printf("Phone book is empty\n");
    return;
  }

  // Search for the entry in the phone book
  for (int i = 0; i < phone_book->num_entries; i++) {
    if (strcmp(phone_book->entries[i].name, name) == 0) {
      printf("Found entry for %s\n", name);
      return;
    }
  }

  // If the entry is not found, print an error message
  printf("Entry for %s not found\n", name);
}

// Function to display all entries in the phone book
void displayAllEntries(PhoneBook *phone_book) {
  // Check if the phone book is empty
  if (phone_book->num_entries == 0) {
    printf("Phone book is empty\n");
    return;
  }

  // Display all entries in the phone book
  for (int i = 0; i < phone_book->num_entries; i++) {
    printf("%s: %s\n", phone_book->entries[i].name, phone_book->entries[i].phone);
  }
}

int main() {
  // Create a new phone book
  PhoneBook phone_book;
  phone_book.num_entries = 0;

  // Add some entries to the phone book
  addEntry(&phone_book, "Alice", "555-1234");
  addEntry(&phone_book, "Bob", "555-5678");
  addEntry(&phone_book, "Charlie", "555-9012");

  // Search for an entry in the phone book
  searchEntry(&phone_book, "Bob");

  // Display all entries in the phone book
  displayAllEntries(&phone_book);

  return 0;
}