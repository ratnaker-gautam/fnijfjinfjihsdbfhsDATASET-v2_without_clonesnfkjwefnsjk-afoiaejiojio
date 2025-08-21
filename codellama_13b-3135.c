//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: satisfied
// PasswordStrengthChecker.c

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to check the strength of a password
int checkPasswordStrength(char *password) {
  // Initialize a score variable to keep track of the password strength
  int score = 0;

  // Check if the password is empty
  if (strlen(password) == 0) {
    return 0;
  }

  // Check for uppercase letters
  for (int i = 0; i < strlen(password); i++) {
    if (isupper(password[i])) {
      score++;
    }
  }

  // Check for lowercase letters
  for (int i = 0; i < strlen(password); i++) {
    if (islower(password[i])) {
      score++;
    }
  }

  // Check for numbers
  for (int i = 0; i < strlen(password); i++) {
    if (isdigit(password[i])) {
      score++;
    }
  }

  // Check for special characters
  for (int i = 0; i < strlen(password); i++) {
    if (!isalnum(password[i])) {
      score++;
    }
  }

  // Return the score
  return score;
}

int main() {
  // Test the password strength checker
  char *password = "Password123";
  int strength = checkPasswordStrength(password);
  printf("Password strength: %d\n", strength);
  return 0;
}