//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORDS 10
#define MAX_LENGTH 20

// Global variables
char passwords[MAX_PASSWORDS][MAX_LENGTH];
int numPasswords = 0;

// Function to get a password from the user
void getPassword() {
  printf("Oh my gosh, you want me to get a password from you? Well, okay then! \n");
  printf("Please enter your password: ");
  fgets(passwords[numPasswords], MAX_LENGTH, stdin);
  passwords[numPasswords][strcspn(passwords[numPasswords], "\n")] = 0;
  numPasswords++;
}

// Function to check if a password is in the list
int isPasswordInList(char *password) {
  int i;
  for (i = 0; i < numPasswords; i++) {
    if (strcmp(passwords[i], password) == 0) {
      return 1;
    }
  }
  return 0;
}

int main() {
  // Initialize the password list
  for (int i = 0; i < MAX_PASSWORDS; i++) {
    passwords[i][0] = 0;
  }

  // Loop until the user wants to stop
  while (1) {
    // Ask the user for a password
    getPassword();

    // Check if the password is in the list
    if (isPasswordInList(passwords[numPasswords - 1])) {
      printf("Wow, that password is already in the list! \n");
    } else {
      // Add the password to the list
      strcpy(passwords[numPasswords - 1], passwords[numPasswords - 1]);
      numPasswords++;
    }

    // Ask the user if they want to stop
    printf("Do you want to stop? (y/n): ");
    char response = getchar();
    if (response == 'y' || response == 'Y') {
      break;
    }
  }

  // Print the password list
  for (int i = 0; i < numPasswords; i++) {
    printf("%d: %s\n", i + 1, passwords[i]);
  }

  return 0;
}