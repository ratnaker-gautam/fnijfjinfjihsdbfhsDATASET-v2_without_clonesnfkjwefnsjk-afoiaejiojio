//GEMINI-pro DATASET v1.0 Category: Password management ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a password.
#define MAX_PASSWORD_LENGTH 256

// Define the number of password entries.
#define NUM_PASSWORD_ENTRIES 10

// Define the structure of a password entry.
typedef struct {
  char name[MAX_PASSWORD_LENGTH];
  char password[MAX_PASSWORD_LENGTH];
} PasswordEntry;

// Declare an array of password entries.
PasswordEntry passwordEntries[NUM_PASSWORD_ENTRIES];

// Function to add a password entry.
void addPasswordEntry(char *name, char *password) {
  // Find the first empty entry.
  int i;
  for (i = 0; i < NUM_PASSWORD_ENTRIES; i++) {
    if (passwordEntries[i].name[0] == '\0') {
      break;
    }
  }

  // If there is no empty entry, exit.
  if (i == NUM_PASSWORD_ENTRIES) {
    printf("Error: No more password entries available.\n");
    return;
  }

  // Copy the name and password into the entry.
  strcpy(passwordEntries[i].name, name);
  strcpy(passwordEntries[i].password, password);
}

// Function to get a password entry.
PasswordEntry *getPasswordEntry(char *name) {
  // Find the entry with the given name.
  int i;
  for (i = 0; i < NUM_PASSWORD_ENTRIES; i++) {
    if (strcmp(passwordEntries[i].name, name) == 0) {
      break;
    }
  }

  // If the entry does not exist, return NULL.
  if (i == NUM_PASSWORD_ENTRIES) {
    return NULL;
  }

  // Return the entry.
  return &passwordEntries[i];
}

// Function to delete a password entry.
void deletePasswordEntry(char *name) {
  // Find the entry with the given name.
  int i;
  for (i = 0; i < NUM_PASSWORD_ENTRIES; i++) {
    if (strcmp(passwordEntries[i].name, name) == 0) {
      break;
    }
  }

  // If the entry does not exist, exit.
  if (i == NUM_PASSWORD_ENTRIES) {
    printf("Error: Password entry not found.\n");
    return;
  }

  // Delete the entry.
  passwordEntries[i].name[0] = '\0';
  passwordEntries[i].password[0] = '\0';
}

// Function to print all password entries.
void printPasswordEntries() {
  // Print the entries.
  int i;
  for (i = 0; i < NUM_PASSWORD_ENTRIES; i++) {
    if (passwordEntries[i].name[0] != '\0') {
      printf("%s: %s\n", passwordEntries[i].name, passwordEntries[i].password);
    }
  }
}

// Main function.
int main() {
  // Add some password entries.
  addPasswordEntry("Google", "password123");
  addPasswordEntry("Facebook", "password456");
  addPasswordEntry("Twitter", "password789");

  // Get a password entry.
  PasswordEntry *entry = getPasswordEntry("Google");
  if (entry != NULL) {
    printf("Password for Google: %s\n", entry->password);
  } else {
    printf("Password entry for Google not found.\n");
  }

  // Delete a password entry.
  deletePasswordEntry("Twitter");

  // Print all password entries.
  printPasswordEntries();

  return 0;
}