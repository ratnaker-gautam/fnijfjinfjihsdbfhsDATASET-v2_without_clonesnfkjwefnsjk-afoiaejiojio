//GEMINI-pro DATASET v1.0 Category: Password management ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a password
#define MAX_PASSWORD_LENGTH 100

// Define the structure of a password entry
typedef struct password_entry {
  char website[MAX_PASSWORD_LENGTH];
  char username[MAX_PASSWORD_LENGTH];
  char password[MAX_PASSWORD_LENGTH];
} password_entry;

// Define the maximum number of password entries
#define MAX_PASSWORD_ENTRIES 100

// Define the global array of password entries
password_entry password_entries[MAX_PASSWORD_ENTRIES];

// Define the current number of password entries
int num_password_entries = 0;

// Function to add a new password entry
void add_password_entry(char *website, char *username, char *password) {
  // Check if the array of password entries is full
  if (num_password_entries == MAX_PASSWORD_ENTRIES) {
    printf("Error: The array of password entries is full.\n");
    return;
  }

  // Copy the website, username, and password into the new password entry
  strcpy(password_entries[num_password_entries].website, website);
  strcpy(password_entries[num_password_entries].username, username);
  strcpy(password_entries[num_password_entries].password, password);

  // Increment the current number of password entries
  num_password_entries++;
}

// Function to delete a password entry
void delete_password_entry(int index) {
  // Check if the index is valid
  if (index < 0 || index >= num_password_entries) {
    printf("Error: The index is invalid.\n");
    return;
  }

  // Shift the remaining password entries down one index
  for (int i = index + 1; i < num_password_entries; i++) {
    password_entries[i - 1] = password_entries[i];
  }

  // Decrement the current number of password entries
  num_password_entries--;
}

// Function to print all password entries
void print_password_entries() {
  // Iterate over the array of password entries
  for (int i = 0; i < num_password_entries; i++) {
    // Print the website, username, and password
    printf("%s %s %s\n", password_entries[i].website, password_entries[i].username, password_entries[i].password);
  }
}

// Main function
int main() {
  // Add some sample password entries
  add_password_entry("www.google.com", "username", "password");
  add_password_entry("www.facebook.com", "username", "password");
  add_password_entry("www.amazon.com", "username", "password");

  // Print all password entries
  print_password_entries();

  // Delete a password entry
  delete_password_entry(1);

  // Print all password entries
  print_password_entries();

  return 0;
}