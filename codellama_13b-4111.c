//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: retro
// Retro Style Phone Book Program

#include <stdio.h>

// Structure to store phone number and name
struct PhoneBookEntry {
  char name[50];
  char phoneNumber[15];
};

// Array to store phone book entries
struct PhoneBookEntry phoneBook[100];

// Function to add a new entry to the phone book
void addEntry(struct PhoneBookEntry newEntry) {
  // Loop through the phone book array
  for (int i = 0; i < 100; i++) {
    // Check if the current entry is empty
    if (phoneBook[i].name[0] == '\0') {
      // Add the new entry to the array
      phoneBook[i] = newEntry;
      break;
    }
  }
}

// Function to search for an entry in the phone book
void searchEntry(char *name) {
  // Loop through the phone book array
  for (int i = 0; i < 100; i++) {
    // Check if the current entry matches the search name
    if (strcmp(phoneBook[i].name, name) == 0) {
      // Print the entry
      printf("Name: %s\nPhone Number: %s\n", phoneBook[i].name, phoneBook[i].phoneNumber);
      break;
    }
  }
}

// Function to display all entries in the phone book
void displayEntries() {
  // Loop through the phone book array
  for (int i = 0; i < 100; i++) {
    // Check if the current entry is not empty
    if (phoneBook[i].name[0] != '\0') {
      // Print the entry
      printf("Name: %s\nPhone Number: %s\n", phoneBook[i].name, phoneBook[i].phoneNumber);
    }
  }
}

int main() {
  // Add some test entries to the phone book
  struct PhoneBookEntry newEntry1 = {"John Doe", "123-456-7890"};
  struct PhoneBookEntry newEntry2 = {"Jane Doe", "987-654-3210"};
  struct PhoneBookEntry newEntry3 = {"John Smith", "098-765-4321"};
  addEntry(newEntry1);
  addEntry(newEntry2);
  addEntry(newEntry3);

  // Search for an entry in the phone book
  searchEntry("John Doe");

  // Display all entries in the phone book
  displayEntries();

  return 0;
}