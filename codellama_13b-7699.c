//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: peaceful
// PhoneBook.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a phone book entry
typedef struct {
  char name[50];
  char number[50];
} PhoneBookEntry;

// Function to add an entry to the phone book
void addEntry(PhoneBookEntry *phoneBook, int size, char *name, char *number) {
  // Check if the phone book is full
  if (size >= 50) {
    printf("Phone book is full.\n");
    return;
  }

  // Add the new entry to the phone book
  strcpy(phoneBook[size].name, name);
  strcpy(phoneBook[size].number, number);
  size++;
}

// Function to search for an entry in the phone book
int searchEntry(PhoneBookEntry *phoneBook, int size, char *name) {
  // Search for the entry in the phone book
  for (int i = 0; i < size; i++) {
    if (strcmp(phoneBook[i].name, name) == 0) {
      return i;
    }
  }

  // If the entry is not found, return -1
  return -1;
}

// Function to display all entries in the phone book
void displayEntries(PhoneBookEntry *phoneBook, int size) {
  // Display all entries in the phone book
  for (int i = 0; i < size; i++) {
    printf("%s: %s\n", phoneBook[i].name, phoneBook[i].number);
  }
}

int main() {
  // Create an array to store the phone book entries
  PhoneBookEntry phoneBook[50];
  int size = 0;

  // Add some entries to the phone book
  addEntry(phoneBook, size, "John", "555-1234");
  addEntry(phoneBook, size, "Jane", "555-5678");
  addEntry(phoneBook, size, "Bob", "555-9012");

  // Search for an entry in the phone book
  int index = searchEntry(phoneBook, size, "Jane");
  if (index != -1) {
    printf("Jane's number is %s\n", phoneBook[index].number);
  } else {
    printf("Jane is not in the phone book\n");
  }

  // Display all entries in the phone book
  displayEntries(phoneBook, size);

  return 0;
}