//Code Llama-13B DATASET v1.0 Category: Password management ; Style: dynamic
// Dynamic password management example program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct for storing passwords
typedef struct {
  char *username;
  char *password;
} Password;

// Function to add a new password
void add_password(Password *passwords, int *num_passwords, char *username, char *password) {
  // Check if the username already exists
  for (int i = 0; i < *num_passwords; i++) {
    if (strcmp(passwords[i].username, username) == 0) {
      // If the username already exists, update the password
      strcpy(passwords[i].password, password);
      return;
    }
  }
  // If the username doesn't exist, add a new password
  passwords[*num_passwords].username = strdup(username);
  passwords[*num_passwords].password = strdup(password);
  *num_passwords += 1;
}

// Function to retrieve a password
void get_password(Password *passwords, int num_passwords, char *username) {
  // Find the password for the given username
  for (int i = 0; i < num_passwords; i++) {
    if (strcmp(passwords[i].username, username) == 0) {
      printf("%s\n", passwords[i].password);
      return;
    }
  }
  // If the username doesn't exist, print an error message
  printf("Invalid username\n");
}

// Function to delete a password
void delete_password(Password *passwords, int *num_passwords, char *username) {
  // Find the index of the password to delete
  for (int i = 0; i < *num_passwords; i++) {
    if (strcmp(passwords[i].username, username) == 0) {
      // Free the memory allocated for the password
      free(passwords[i].username);
      free(passwords[i].password);
      // Shift the remaining passwords left
      for (int j = i; j < *num_passwords - 1; j++) {
        passwords[j].username = passwords[j + 1].username;
        passwords[j].password = passwords[j + 1].password;
      }
      *num_passwords -= 1;
      return;
    }
  }
  // If the username doesn't exist, print an error message
  printf("Invalid username\n");
}

int main() {
  // Initialize the password array and number of passwords
  Password passwords[10];
  int num_passwords = 0;
  // Add some passwords
  add_password(passwords, &num_passwords, "user1", "password1");
  add_password(passwords, &num_passwords, "user2", "password2");
  add_password(passwords, &num_passwords, "user3", "password3");
  // Get a password
  get_password(passwords, num_passwords, "user1");
  // Delete a password
  delete_password(passwords, &num_passwords, "user2");
  // Get a password again to make sure it was deleted
  get_password(passwords, num_passwords, "user2");
  return 0;
}