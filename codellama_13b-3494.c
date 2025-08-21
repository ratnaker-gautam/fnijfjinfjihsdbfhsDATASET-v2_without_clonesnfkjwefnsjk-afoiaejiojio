//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: detailed
/*
 * C Password Strength Checker Example
 *
 * This program checks the strength of a given password
 * and provides feedback on its strength.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the minimum password length
#define MIN_LENGTH 8

// Define the maximum password length
#define MAX_LENGTH 30

// Define the minimum number of required characters
#define MIN_CHARS 3

// Define the minimum number of required numbers
#define MIN_NUMBERS 2

// Define the minimum number of required special characters
#define MIN_SPECIAL_CHARS 1

// Define the minimum number of required uppercase letters
#define MIN_UPPERCASE 2

// Define the minimum number of required lowercase letters
#define MIN_LOWERCASE 2

// Define the minimum number of required digits
#define MIN_DIGITS 2

// Define the minimum number of required special characters
#define MIN_SPECIAL_CHARS 1

// Define the list of special characters
char *special_chars = "!@#$%^&*()_+-=[]{}|;':\"<>,./?";

// Define the list of uppercase letters
char *uppercase_letters = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

// Define the list of lowercase letters
char *lowercase_letters = "abcdefghijklmnopqrstuvwxyz";

// Define the list of digits
char *digits = "0123456789";

// Define the list of required characters
char *required_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+-=[]{}|;':\"<>,./?";

// Define the function to check the password strength
int check_password_strength(char *password) {
  int length = strlen(password);
  int uppercase_count = 0;
  int lowercase_count = 0;
  int digit_count = 0;
  int special_count = 0;
  int required_count = 0;
  int i;

  // Check the length of the password
  if (length < MIN_LENGTH) {
    return 0;
  }

  // Check the number of required characters
  for (i = 0; i < length; i++) {
    if (strchr(required_chars, password[i]) != NULL) {
      required_count++;
    }
  }
  if (required_count < MIN_CHARS) {
    return 0;
  }

  // Check the number of uppercase letters
  for (i = 0; i < length; i++) {
    if (strchr(uppercase_letters, password[i]) != NULL) {
      uppercase_count++;
    }
  }
  if (uppercase_count < MIN_UPPERCASE) {
    return 0;
  }

  // Check the number of lowercase letters
  for (i = 0; i < length; i++) {
    if (strchr(lowercase_letters, password[i]) != NULL) {
      lowercase_count++;
    }
  }
  if (lowercase_count < MIN_LOWERCASE) {
    return 0;
  }

  // Check the number of digits
  for (i = 0; i < length; i++) {
    if (strchr(digits, password[i]) != NULL) {
      digit_count++;
    }
  }
  if (digit_count < MIN_DIGITS) {
    return 0;
  }

  // Check the number of special characters
  for (i = 0; i < length; i++) {
    if (strchr(special_chars, password[i]) != NULL) {
      special_count++;
    }
  }
  if (special_count < MIN_SPECIAL_CHARS) {
    return 0;
  }

  // Check if the password is valid
  if (length >= MIN_LENGTH && required_count >= MIN_CHARS && uppercase_count >= MIN_UPPERCASE && lowercase_count >= MIN_LOWERCASE && digit_count >= MIN_DIGITS && special_count >= MIN_SPECIAL_CHARS) {
    return 1;
  }

  return 0;
}

int main() {
  char password[MAX_LENGTH + 1];
  int valid;

  // Get the password from the user
  printf("Enter password: ");
  fgets(password, MAX_LENGTH + 1, stdin);

  // Check the password strength
  valid = check_password_strength(password);

  // Print the result
  if (valid) {
    printf("Password is valid.\n");
  } else {
    printf("Password is not valid.\n");
  }

  return 0;
}