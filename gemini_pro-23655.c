//GEMINI-pro DATASET v1.0 Category: Password Strength Checker ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the minimum password length.
#define MIN_PASSWORD_LENGTH 8

// Define the maximum password length.
#define MAX_PASSWORD_LENGTH 64

// Define the character classes for the password.
#define CHAR_CLASS_LOWERCASE 0x01
#define CHAR_CLASS_UPPERCASE 0x02
#define CHAR_CLASS_DIGIT 0x04
#define CHAR_CLASS_SYMBOL 0x08

// Define the password strength levels.
#define PASSWORD_STRENGTH_WEAK 0
#define PASSWORD_STRENGTH_MEDIUM 1
#define PASSWORD_STRENGTH_STRONG 2

// Function to calculate the password strength.
int calculate_password_strength(char *password) {
  // Initialize the password strength.
  int password_strength = PASSWORD_STRENGTH_WEAK;

  // Check the password length.
  if (strlen(password) < MIN_PASSWORD_LENGTH) {
    return PASSWORD_STRENGTH_WEAK;
  } else if (strlen(password) > MAX_PASSWORD_LENGTH) {
    return PASSWORD_STRENGTH_WEAK;
  }

  // Check the password character classes.
  int char_classes = 0;
  for (int i = 0; i < strlen(password); i++) {
    char c = password[i];
    if (c >= 'a' && c <= 'z') {
      char_classes |= CHAR_CLASS_LOWERCASE;
    } else if (c >= 'A' && c <= 'Z') {
      char_classes |= CHAR_CLASS_UPPERCASE;
    } else if (c >= '0' && c <= '9') {
      char_classes |= CHAR_CLASS_DIGIT;
    } else {
      char_classes |= CHAR_CLASS_SYMBOL;
    }
  }

  // Check the password strength based on the character classes.
  if (char_classes == CHAR_CLASS_LOWERCASE || char_classes == CHAR_CLASS_UPPERCASE || char_classes == CHAR_CLASS_DIGIT || char_classes == CHAR_CLASS_SYMBOL) {
    password_strength = PASSWORD_STRENGTH_WEAK;
  } else if (char_classes == (CHAR_CLASS_LOWERCASE | CHAR_CLASS_UPPERCASE) || char_classes == (CHAR_CLASS_LOWERCASE | CHAR_CLASS_DIGIT) || char_classes == (CHAR_CLASS_LOWERCASE | CHAR_CLASS_SYMBOL) || char_classes == (CHAR_CLASS_UPPERCASE | CHAR_CLASS_DIGIT) || char_classes == (CHAR_CLASS_UPPERCASE | CHAR_CLASS_SYMBOL) || char_classes == (CHAR_CLASS_DIGIT | CHAR_CLASS_SYMBOL)) {
    password_strength = PASSWORD_STRENGTH_MEDIUM;
  } else if (char_classes == (CHAR_CLASS_LOWERCASE | CHAR_CLASS_UPPERCASE | CHAR_CLASS_DIGIT) || char_classes == (CHAR_CLASS_LOWERCASE | CHAR_CLASS_UPPERCASE | CHAR_CLASS_SYMBOL) || char_classes == (CHAR_CLASS_LOWERCASE | CHAR_CLASS_DIGIT | CHAR_CLASS_SYMBOL) || char_classes == (CHAR_CLASS_UPPERCASE | CHAR_CLASS_DIGIT | CHAR_CLASS_SYMBOL)) {
    password_strength = PASSWORD_STRENGTH_STRONG;
  }

  // Return the password strength.
  return password_strength;
}

// Function to test the password strength checker.
int main() {
  // Test passwords with different strengths.
  char *passwords[] = {
    "password",
    "Password123",
    "P@ssw0rd",
    "P@ssw0rd123",
    "P@ssw0rd123!",
  };

  // Print the password strength for each password.
  for (int i = 0; i < sizeof(passwords) / sizeof(char *); i++) {
    int password_strength = calculate_password_strength(passwords[i]);
    printf("Password: %s, Strength: %d\n", passwords[i], password_strength);
  }

  return 0;
}