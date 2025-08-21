//GEMINI-pro DATASET v1.0 Category: Password management ; Style: safe
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 10
#define MAX_PASSWORD_LENGTH 32

typedef struct {
  char username[MAX_PASSWORD_LENGTH];
  char password[MAX_PASSWORD_LENGTH];
} Password;

// Function to create a new password entry
Password* create_password(char* username, char* password) {
  Password* new_password = malloc(sizeof(Password));
  if (new_password == NULL) {
    return NULL;
  }

  strcpy(new_password->username, username);
  strcpy(new_password->password, password);

  return new_password;
}

// Function to add a new password entry to the list of passwords
bool add_password(Password** passwords, int* num_passwords, Password* new_password) {
  if (*num_passwords >= MAX_PASSWORDS) {
    return false;
  }

  passwords[*num_passwords] = new_password;
  (*num_passwords)++;

  return true;
}

// Function to find a password entry by username
Password* find_password(Password** passwords, int num_passwords, char* username) {
  for (int i = 0; i < num_passwords; i++) {
    if (strcmp(passwords[i]->username, username) == 0) {
      return passwords[i];
    }
  }

  return NULL;
}

// Function to delete a password entry by username
bool delete_password(Password** passwords, int* num_passwords, char* username) {
  for (int i = 0; i < *num_passwords; i++) {
    if (strcmp(passwords[i]->username, username) == 0) {
      free(passwords[i]);
      passwords[i] = passwords[*num_passwords - 1];
      (*num_passwords)--;
      return true;
    }
  }

  return false;
}

// Function to print all password entries
void print_passwords(Password** passwords, int num_passwords) {
  for (int i = 0; i < num_passwords; i++) {
    printf("%s: %s\n", passwords[i]->username, passwords[i]->password);
  }
}

// Main function
int main() {
  Password* passwords[MAX_PASSWORDS];
  int num_passwords = 0;

  // Create some password entries
  Password* password1 = create_password("username1", "password1");
  Password* password2 = create_password("username2", "password2");
  Password* password3 = create_password("username3", "password3");

  // Add the password entries to the list of passwords
  add_password(passwords, &num_passwords, password1);
  add_password(passwords, &num_passwords, password2);
  add_password(passwords, &num_passwords, password3);

  // Find a password entry by username
  Password* found_password = find_password(passwords, num_passwords, "username2");

  // Print the found password entry
  printf("Found password: %s: %s\n", found_password->username, found_password->password);

  // Delete a password entry by username
  delete_password(passwords, &num_passwords, "username3");

  // Print all password entries
  print_passwords(passwords, num_passwords);

  // Free the allocated memory
  for (int i = 0; i < num_passwords; i++) {
    free(passwords[i]);
  }

  return 0;
}