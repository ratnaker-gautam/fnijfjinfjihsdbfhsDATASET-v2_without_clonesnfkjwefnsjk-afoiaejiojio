//GEMINI-pro DATASET v1.0 Category: Password management ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a password
#define MAX_PASS_LEN 128

// Define the number of passwords to store
#define NUM_PASSWORDS 10

// Define the structure of a password entry
typedef struct {
  char username[32];
  char password[MAX_PASS_LEN];
} password_entry;

// Declare an array of password entries
password_entry passwords[NUM_PASSWORDS];

// Declare the functions
void add_password(char *username, char *password);
void get_password(char *username, char *password);
void list_passwords();

// Main function
int main() {
  // Add some sample passwords
  add_password("admin", "password123");
  add_password("user1", "password456");
  add_password("user2", "password789");

  // Get a password
  char username[32];
  char password[MAX_PASS_LEN];
  printf("Enter username: ");
  scanf("%s", username);
  get_password(username, password);
  printf("Password: %s\n", password);

  // List all passwords
  list_passwords();

  return 0;
}

// Add a password to the list
void add_password(char *username, char *password) {
  // Find an empty slot in the array
  int i;
  for (i = 0; i < NUM_PASSWORDS; i++) {
    if (passwords[i].username[0] == '\0') {
      break;
    }
  }

  // If there is no empty slot, return an error
  if (i == NUM_PASSWORDS) {
    printf("Error: Password list is full\n");
    return;
  }

  // Copy the username and password to the array
  strcpy(passwords[i].username, username);
  strcpy(passwords[i].password, password);
}

// Get a password from the list
void get_password(char *username, char *password) {
  // Find the password in the array
  int i;
  for (i = 0; i < NUM_PASSWORDS; i++) {
    if (strcmp(passwords[i].username, username) == 0) {
      break;
    }
  }

  // If the password was not found, return an error
  if (i == NUM_PASSWORDS) {
    printf("Error: Password not found\n");
    return;
  }

  // Copy the password to the output buffer
  strcpy(password, passwords[i].password);
}

// List all passwords in the list
void list_passwords() {
  // Iterate over the array and print each password
  int i;
  for (i = 0; i < NUM_PASSWORDS; i++) {
    if (passwords[i].username[0] != '\0') {
      printf("%s: %s\n", passwords[i].username, passwords[i].password);
    }
  }
}