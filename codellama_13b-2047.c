//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: genius
/*
 * Password Strength Checker
 *
 * This program checks the strength of a password and gives a score
 * based on its complexity.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to check the strength of a password
int check_password_strength(char *password) {
  int score = 0;

  // Check the length of the password
  if (strlen(password) > 8) {
    score += 10;
  }

  // Check for uppercase, lowercase, and digits
  if (strchr(password, toupper(password[0])) != NULL) {
    score += 20;
  }
  if (strchr(password, tolower(password[0])) != NULL) {
    score += 20;
  }
  if (strchr(password, password[0]) != NULL) {
    score += 20;
  }

  // Check for special characters
  if (strchr(password, '!') != NULL) {
    score += 10;
  }
  if (strchr(password, '@') != NULL) {
    score += 10;
  }
  if (strchr(password, '#') != NULL) {
    score += 10;
  }

  // Return the score
  return score;
}

// Function to display the password strength
void display_password_strength(int score) {
  if (score >= 80) {
    printf("Password is strong!\n");
  } else if (score >= 60) {
    printf("Password is medium strength!\n");
  } else {
    printf("Password is weak!\n");
  }
}

// Main function
int main() {
  // Declare variables
  char password[100];
  int score;

  // Get the password from the user
  printf("Enter password: ");
  fgets(password, 100, stdin);

  // Check the strength of the password
  score = check_password_strength(password);

  // Display the password strength
  display_password_strength(score);

  return 0;
}