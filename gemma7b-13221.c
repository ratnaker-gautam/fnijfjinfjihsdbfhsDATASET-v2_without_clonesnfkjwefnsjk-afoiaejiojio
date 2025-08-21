//Gemma-7B DATASET v1.0 Category: Intrusion detection system ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to check if a string is a valid password
int valid_password(char *password) {
  // Minimum length of password is 8 characters
  if (strlen(password) < 8) {
    return 0;
  }

  // Password must contain a number
  if (!isdigit(*password) && !isdigit(*(password + 1))) {
    return 0;
  }

  // Password must contain a letter
  if (!islower(*password) && !isupper(*password)) {
    return 0;
  }

  // Password must contain a special character
  if (!ispunct(*password) && !ispunct(*(password + 1))) {
    return 0;
  }

  // Password is valid
  return 1;
}

// Function to detect intrusion
void detect_intrusion() {
  // Get the user's input
  char input[256];
  printf("Enter your password: ");
  fgets(input, 256, stdin);

  // Check if the password is valid
  if (!valid_password(input)) {
    // Password is invalid, print an error message
    printf("Invalid password.\n");
  } else {
    // Password is valid, print a welcome message
    printf("Welcome to the system.\n");
  }
}

int main() {
  // Detect intrusion
  detect_intrusion();

  return 0;
}