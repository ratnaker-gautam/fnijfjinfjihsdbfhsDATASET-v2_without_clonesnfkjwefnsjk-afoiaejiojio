//GEMINI-pro DATASET v1.0 Category: Password management ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a password
#define MAX_PASS_LEN 256

// Define the number of passwords to store
#define NUM_PASSWORDS 10

// Define the structure of a password entry
typedef struct {
  char username[MAX_PASS_LEN];
  char password[MAX_PASS_LEN];
} password_entry;

// Define the array of password entries
password_entry passwords[NUM_PASSWORDS];

// Define the current number of password entries
int num_passwords = 0;

// Define the function to add a password entry
void add_password(char *username, char *password) {
  // Check if the array of password entries is full
  if (num_passwords == NUM_PASSWORDS) {
    printf("Error: The array of password entries is full.\n");
    return;
  }

  // Copy the username and password into the array of password entries
  strcpy(passwords[num_passwords].username, username);
  strcpy(passwords[num_passwords].password, password);

  // Increment the current number of password entries
  num_passwords++;
}

// Define the function to find a password entry
password_entry *find_password(char *username) {
  // Iterate over the array of password entries
  for (int i = 0; i < num_passwords; i++) {
    // Check if the username matches the username of the current password entry
    if (strcmp(passwords[i].username, username) == 0) {
      // Return the current password entry
      return &passwords[i];
    }
  }

  // Return NULL if the username was not found
  return NULL;
}

// Define the function to delete a password entry
void delete_password(char *username) {
  // Find the password entry
  password_entry *password = find_password(username);

  // Check if the password entry was found
  if (password == NULL) {
    printf("Error: The password entry was not found.\n");
    return;
  }

  // Shift the remaining password entries down one position
  for (int i = 0; i < num_passwords; i++) {
    if (&passwords[i] > password) {
      passwords[i - 1] = passwords[i];
    }
  }

  // Decrement the current number of password entries
  num_passwords--;
}

// Define the function to print the array of password entries
void print_passwords() {
  // Iterate over the array of password entries
  for (int i = 0; i < num_passwords; i++) {
    // Print the username and password of the current password entry
    printf("%s: %s\n", passwords[i].username, passwords[i].password);
  }
}

// Define the main function
int main() {
  // Add some password entries to the array
  add_password("user1", "password1");
  add_password("user2", "password2");
  add_password("user3", "password3");

  // Find a password entry
  password_entry *password = find_password("user2");

  // Check if the password entry was found
  if (password == NULL) {
    printf("Error: The password entry was not found.\n");
    return 1;
  }

  // Print the username and password of the found password entry
  printf("Username: %s\n", password->username);
  printf("Password: %s\n", password->password);

  // Delete a password entry
  delete_password("user3");

  // Print the array of password entries
  print_passwords();

  return 0;
}