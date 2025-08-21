//GEMINI-pro DATASET v1.0 Category: Password management ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a password
#define MAX_PASSWORD_LENGTH 100

// Define the number of passwords to store
#define NUM_PASSWORDS 10

// Define the structure of a password
typedef struct {
  char username[MAX_PASSWORD_LENGTH];
  char password[MAX_PASSWORD_LENGTH];
} Password;

// Define the array of passwords
Password passwords[NUM_PASSWORDS];

// Function to add a new password to the array
void add_password(char *username, char *password) {
  // Check if the array is full
  if (passwords[NUM_PASSWORDS - 1].username[0] != '\0') {
    printf("Error: The password array is full.\n");
    return;
  }

  // Copy the username and password into the array
  strcpy(passwords[NUM_PASSWORDS - 1].username, username);
  strcpy(passwords[NUM_PASSWORDS - 1].password, password);
}

// Function to find a password in the array
Password *find_password(char *username) {
  // Iterate over the array
  for (int i = 0; i < NUM_PASSWORDS; i++) {
    // Check if the username matches
    if (strcmp(passwords[i].username, username) == 0) {
      // Return the password
      return &passwords[i];
    }
  }

  // Return NULL if the password was not found
  return NULL;
}

// Function to delete a password from the array
void delete_password(char *username) {
  // Find the password in the array
  Password *password = find_password(username);

  // Check if the password was found
  if (password == NULL) {
    printf("Error: The password was not found.\n");
    return;
  }

  // Delete the password from the array
  strcpy(password->username, "");
  strcpy(password->password, "");
}

// Function to print the passwords in the array
void print_passwords() {
  // Iterate over the array
  for (int i = 0; i < NUM_PASSWORDS; i++) {
    // Check if the password is empty
    if (passwords[i].username[0] == '\0') {
      continue;
    }

    // Print the password
    printf("%s: %s\n", passwords[i].username, passwords[i].password);
  }
}

// Main function
int main() {
  // Add some passwords to the array
  add_password("admin", "password123");
  add_password("user1", "password456");
  add_password("user2", "password789");

  // Find a password in the array
  Password *password = find_password("user1");

  // Check if the password was found
  if (password != NULL) {
    printf("Found password: %s\n", password->password);
  } else {
    printf("Password not found.\n");
  }

  // Delete a password from the array
  delete_password("user2");

  // Print the passwords in the array
  print_passwords();

  return 0;
}