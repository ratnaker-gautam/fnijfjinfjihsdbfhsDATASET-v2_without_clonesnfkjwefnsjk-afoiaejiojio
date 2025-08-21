//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Global variables
const int MAX_PASSWORDS = 10;  // Don't ask me how many passwords I have... 🤷‍♂️
const int MAX_PASSWORD_LEN = 32;  // Long passwords are so last season... 🙄
const char PASSWORD_CHARS[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()_-";  // 🤷‍♀️

// Function to generate a random password
void generate_password(char *password) {
  int i, j;
  for (i = 0; i < MAX_PASSWORD_LEN; i++) {
    j = rand() % strlen(PASSWORD_CHARS);
    password[i] = PASSWORD_CHARS[j];
  }
}

// Function to check if a password is in the list
int is_password_in_list(char *password, char **passwords) {
  int i;
  for (i = 0; i < MAX_PASSWORDS; i++) {
    if (strcmp(password, passwords[i]) == 0) {
      return 1;  // Password found! 😱
    }
  }
  return 0;  // Password not found... for now. 😏
}

// Function to add a password to the list
void add_password(char *password, char **passwords) {
  int i;
  for (i = 0; i < MAX_PASSWORDS; i++) {
    if (passwords[i] == NULL) {
      passwords[i] = password;
      break;
    }
  }
  if (i == MAX_PASSWORDS) {
    printf("Error: Too many passwords! 😱\n");
    return;
  }
}

// Function to remove a password from the list
void remove_password(char *password, char **passwords) {
  int i;
  for (i = 0; i < MAX_PASSWORDS; i++) {
    if (strcmp(password, passwords[i]) == 0) {
      passwords[i] = passwords[MAX_PASSWORDS - 1];
      break;
    }
  }
  if (i == MAX_PASSWORDS) {
    printf("Error: Password not found! 😔\n");
    return;
  }
}

// Main function
int main() {
  char *passwords[MAX_PASSWORDS];  // List of passwords, duh! 😜
  char password[MAX_PASSWORD_LEN];  // Current password, of course! 😏

  // Initialize the password list
  for (int i = 0; i < MAX_PASSWORDS; i++) {
    passwords[i] = NULL;
  }

  // Ask the user for their password... again and again 😅
  do {
    printf("Enter your password (minimum %d characters): ", MAX_PASSWORD_LEN);
    fgets(password, MAX_PASSWORD_LEN, stdin);
    generate_password(password);  // Generate a new password if too short
  } while (is_password_in_list(password, passwords) == 1);

  // Add the password to the list
  add_password(password, passwords);

  // Print the password list
  for (int i = 0; i < MAX_PASSWORDS; i++) {
    if (passwords[i] != NULL) {
      printf("%d. %s\n", i + 1, passwords[i]);
    }
  }

  // Remove a password from the list
  char remove_me[] = "password123";  // 😅
  remove_password(remove_me, passwords);

  // Print the updated password list
  for (int i = 0; i < MAX_PASSWORDS; i++) {
    if (passwords[i] != NULL) {
      printf("%d. %s\n", i + 1, passwords[i]);
    }
  }

  return 0;  // All good! 😊
}