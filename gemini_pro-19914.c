//GEMINI-pro DATASET v1.0 Category: Password Strength Checker ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the minimum password length
#define MIN_PASSWORD_LENGTH 8

// Define the maximum password length
#define MAX_PASSWORD_LENGTH 64

// Define the character classes
#define CHAR_CLASS_UPPERCASE 0x01
#define CHAR_CLASS_LOWERCASE 0x02
#define CHAR_CLASS_DIGIT 0x04
#define CHAR_CLASS_SYMBOL 0x08

// Define the password strength levels
#define PASSWORD_STRENGTH_WEAK 0
#define PASSWORD_STRENGTH_MEDIUM 1
#define PASSWORD_STRENGTH_STRONG 2

// Function to check if a character is uppercase
int is_uppercase(char c) {
  return (c >= 'A' && c <= 'Z');
}

// Function to check if a character is lowercase
int is_lowercase(char c) {
  return (c >= 'a' && c <= 'z');
}

// Function to check if a character is a digit
int is_digit(char c) {
  return (c >= '0' && c <= '9');
}

// Function to check if a character is a symbol
int is_symbol(char c) {
  return (!is_uppercase(c) && !is_lowercase(c) && !is_digit(c));
}

// Function to check if a password is strong enough
int is_strong_password(char *password) {
  int strength = 0;
  int length = strlen(password);

  // Check if the password is long enough
  if (length < MIN_PASSWORD_LENGTH) {
    return PASSWORD_STRENGTH_WEAK;
  }

  // Check if the password contains at least one uppercase character
  for (int i = 0; i < length; i++) {
    if (is_uppercase(password[i])) {
      strength |= CHAR_CLASS_UPPERCASE;
      break;
    }
  }

  // Check if the password contains at least one lowercase character
  for (int i = 0; i < length; i++) {
    if (is_lowercase(password[i])) {
      strength |= CHAR_CLASS_LOWERCASE;
      break;
    }
  }

  // Check if the password contains at least one digit
  for (int i = 0; i < length; i++) {
    if (is_digit(password[i])) {
      strength |= CHAR_CLASS_DIGIT;
      break;
    }
  }

  // Check if the password contains at least one symbol
  for (int i = 0; i < length; i++) {
    if (is_symbol(password[i])) {
      strength |= CHAR_CLASS_SYMBOL;
      break;
    }
  }

  // Return the password strength level
  if (strength == (CHAR_CLASS_UPPERCASE | CHAR_CLASS_LOWERCASE | CHAR_CLASS_DIGIT | CHAR_CLASS_SYMBOL)) {
    return PASSWORD_STRENGTH_STRONG;
  } else if (strength == (CHAR_CLASS_UPPERCASE | CHAR_CLASS_LOWERCASE | CHAR_CLASS_DIGIT)) {
    return PASSWORD_STRENGTH_MEDIUM;
  } else {
    return PASSWORD_STRENGTH_WEAK;
  }
}

// Main function
int main() {
  // Define the password
  char *password = "Password123!";

  // Check if the password is strong enough
  int strength = is_strong_password(password);

  // Print the password strength level
  switch (strength) {
    case PASSWORD_STRENGTH_WEAK:
      printf("The password is weak.\n");
      break;
    case PASSWORD_STRENGTH_MEDIUM:
      printf("The password is medium.\n");
      break;
    case PASSWORD_STRENGTH_STRONG:
      printf("The password is strong.\n");
      break;
  }

  return 0;
}