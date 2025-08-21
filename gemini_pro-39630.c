//GEMINI-pro DATASET v1.0 Category: Password management ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a password
#define MAX_PASS_LEN 128

// Define the number of passwords to store
#define NUM_PASSWORDS 10

// Define the structure of a password entry
typedef struct {
  char username[MAX_PASS_LEN];
  char password[MAX_PASS_LEN];
} password_entry;

// Define the array of password entries
password_entry passwords[NUM_PASSWORDS];

// Define the function to add a new password entry
void add_password(char *username, char *password) {
  // Check if the array of password entries is full
  if (passwords[NUM_PASSWORDS - 1].username != NULL) {
    printf("Error: The array of password entries is full.\n");
    return;
  }

  // Copy the username and password into the array of password entries
  strcpy(passwords[NUM_PASSWORDS - 1].username, username);
  strcpy(passwords[NUM_PASSWORDS - 1].password, password);
}

// Define the function to delete a password entry
void delete_password(char *username) {
  // Check if the username is valid
  if (username == NULL) {
    printf("Error: The username is invalid.\n");
    return;
  }

  // Find the password entry with the specified username
  int i;
  for (i = 0; i < NUM_PASSWORDS; i++) {
    if (strcmp(passwords[i].username, username) == 0) {
      break;
    }
  }

  // Check if the password entry was found
  if (i == NUM_PASSWORDS) {
    printf("Error: The password entry was not found.\n");
    return;
  }

  // Delete the password entry
  strcpy(passwords[i].username, "");
  strcpy(passwords[i].password, "");
}

// Define the function to get a password entry
char *get_password(char *username) {
  // Check if the username is valid
  if (username == NULL) {
    printf("Error: The username is invalid.\n");
    return NULL;
  }

  // Find the password entry with the specified username
  int i;
  for (i = 0; i < NUM_PASSWORDS; i++) {
    if (strcmp(passwords[i].username, username) == 0) {
      break;
    }
  }

  // Check if the password entry was found
  if (i == NUM_PASSWORDS) {
    printf("Error: The password entry was not found.\n");
    return NULL;
  }

  // Return the password
  return passwords[i].password;
}

// Define the function to print the array of password entries
void print_passwords() {
  // Print the array of password entries
  int i;
  for (i = 0; i < NUM_PASSWORDS; i++) {
    printf("%s: %s\n", passwords[i].username, passwords[i].password);
  }
}

// Define the main function
int main() {
  // Add some password entries to the array
  add_password("admin", "password");
  add_password("user1", "password1");
  add_password("user2", "password2");

  // Print the array of password entries
  print_passwords();

  // Get the password for the user "user1"
  char *password = get_password("user1");

  // Print the password
  printf("The password for the user \"user1\" is: %s\n", password);

  // Delete the password entry for the user "user2"
  delete_password("user2");

  // Print the array of password entries
  print_passwords();

  return 0;
}