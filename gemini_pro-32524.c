//GEMINI-pro DATASET v1.0 Category: Password management ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 10
#define MAX_PW_LENGTH 32

typedef struct {
  char username[32];
  char password[MAX_PW_LENGTH];
  char website[64];
} PasswordEntry;

// Global array of password entries
PasswordEntry entries[MAX_ENTRIES];

// Number of entries in the array
int numEntries = 0;

// Function to add a new password entry
void addEntry(char *username, char *password, char *website) {
  // Check if the array is full
  if (numEntries == MAX_ENTRIES) {
    printf("Error: Password array is full.\n");
    return;
  }

  // Copy the new entry into the array
  strcpy(entries[numEntries].username, username);
  strcpy(entries[numEntries].password, password);
  strcpy(entries[numEntries].website, website);

  // Increment the number of entries
  numEntries++;
}

// Function to find a password entry by username
PasswordEntry *findEntry(char *username) {
  // Iterate over the array of entries
  for (int i = 0; i < numEntries; i++) {
    // Check if the username matches
    if (strcmp(entries[i].username, username) == 0) {
      // Return the entry
      return &entries[i];
    }
  }

  // Return NULL if the entry was not found
  return NULL;
}

// Function to print all password entries
void printEntries() {
  // Iterate over the array of entries
  for (int i = 0; i < numEntries; i++) {
    // Print the entry
    printf("%s:%s:%s\n", entries[i].username, entries[i].password, entries[i].website);
  }
}

int main() {
  // Add some sample entries
  addEntry("admin", "password", "localhost");
  addEntry("user1", "secret123", "example.com");
  addEntry("user2", "password456", "test.com");

  // Find an entry by username
  PasswordEntry *entry = findEntry("user1");

  // Print the entry
  printf("Entry for user1:\n");
  printf("Username: %s\n", entry->username);
  printf("Password: %s\n", entry->password);
  printf("Website: %s\n", entry->website);

  // Print all entries
  printf("\nAll entries:\n");
  printEntries();

  return 0;
}