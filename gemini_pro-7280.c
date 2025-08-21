//GEMINI-pro DATASET v1.0 Category: Password management ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 256

// Structs
typedef struct {
  char password[MAX_PASSWORD_LENGTH];
  char website[MAX_PASSWORD_LENGTH];
  char username[MAX_PASSWORD_LENGTH];
} PasswordEntry;

typedef struct {
  PasswordEntry passwords[MAX_PASSWORDS];
  int numPasswords;
} PasswordDatabase;

// Functions
void addPassword(PasswordDatabase *db, char *password, char *website, char *username);
void printPassword(PasswordEntry *entry);
void printDatabase(PasswordDatabase *db);
void searchPassword(PasswordDatabase *db, char *website);
void deletePassword(PasswordDatabase *db, char *website);

// Main function
int main() {
  // Initialize the password database
  PasswordDatabase db;
  db.numPasswords = 0;

  // Add some sample passwords
  addPassword(&db, "password1", "website1", "username1");
  addPassword(&db, "password2", "website2", "username2");
  addPassword(&db, "password3", "website3", "username3");

  // Print the password database
  printDatabase(&db);

  // Search for a password
  searchPassword(&db, "website2");

  // Delete a password
  deletePassword(&db, "website3");

  // Print the updated password database
  printDatabase(&db);

  return 0;
}

// Function to add a password to the database
void addPassword(PasswordDatabase *db, char *password, char *website, char *username) {
  // Check if the database is full
  if (db->numPasswords == MAX_PASSWORDS) {
    printf("Error: Password database is full.\n");
    return;
  }

  // Copy the password, website, and username into the database
  strcpy(db->passwords[db->numPasswords].password, password);
  strcpy(db->passwords[db->numPasswords].website, website);
  strcpy(db->passwords[db->numPasswords].username, username);

  // Increment the number of passwords in the database
  db->numPasswords++;
}

// Function to print a password
void printPassword(PasswordEntry *entry) {
  printf("Password: %s\n", entry->password);
  printf("Website: %s\n", entry->website);
  printf("Username: %s\n", entry->username);
  printf("\n");
}

// Function to print the password database
void printDatabase(PasswordDatabase *db) {
  for (int i = 0; i < db->numPasswords; i++) {
    printPassword(&db->passwords[i]);
  }
}

// Function to search for a password
void searchPassword(PasswordDatabase *db, char *website) {
  for (int i = 0; i < db->numPasswords; i++) {
    if (strcmp(db->passwords[i].website, website) == 0) {
      printPassword(&db->passwords[i]);
      return;
    }
  }

  printf("Error: Password not found.\n");
}

// Function to delete a password
void deletePassword(PasswordDatabase *db, char *website) {
  for (int i = 0; i < db->numPasswords; i++) {
    if (strcmp(db->passwords[i].website, website) == 0) {
      // Shift the remaining passwords down one
      for (int j = i; j < db->numPasswords - 1; j++) {
        db->passwords[j] = db->passwords[j + 1];
      }

      // Decrement the number of passwords in the database
      db->numPasswords--;

      return;
    }
  }

  printf("Error: Password not found.\n");
}