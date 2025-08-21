//GEMINI-pro DATASET v1.0 Category: Password Strength Checker ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the minimum and maximum password lengths
#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 32

// Define the character classes used to check password strength
#define CHAR_CLASS_LOWER 1
#define CHAR_CLASS_UPPER 2
#define CHAR_CLASS_DIGIT 4
#define CHAR_CLASS_SPECIAL 8

// Define the minimum number of characters required from each character class
#define MIN_CHAR_CLASS_COUNT 3

// Define the maximum number of consecutive characters allowed
#define MAX_CONSECUTIVE_CHARACTERS 3

// Define the maximum number of repeated characters allowed
#define MAX_REPEATED_CHARACTERS 3

// Define the password strength levels
#define PASSWORD_STRENGTH_WEAK 0
#define PASSWORD_STRENGTH_MEDIUM 1
#define PASSWORD_STRENGTH_STRONG 2

// Function to check if a character is in the given character class
int char_in_class(char c, int char_class) {
  switch (char_class) {
    case CHAR_CLASS_LOWER:
      return islower(c);
    case CHAR_CLASS_UPPER:
      return isupper(c);
    case CHAR_CLASS_DIGIT:
      return isdigit(c);
    case CHAR_CLASS_SPECIAL:
      return ispunct(c);
    default:
      return 0;
  }
}

// Function to check if a password is valid
int is_valid_password(char *password) {
  int length = strlen(password);

  // Check if the password is the correct length
  if (length < MIN_PASSWORD_LENGTH || length > MAX_PASSWORD_LENGTH) {
    return 0;
  }

  // Check if the password contains at least one character from each character class
  int char_class_count = 0;
  char_class_count += char_in_class(password[0], CHAR_CLASS_LOWER);
  char_class_count += char_in_class(password[0], CHAR_CLASS_UPPER);
  char_class_count += char_in_class(password[0], CHAR_CLASS_DIGIT);
  char_class_count += char_in_class(password[0], CHAR_CLASS_SPECIAL);
  for (int i = 1; i < length; i++) {
    char_class_count += char_in_class(password[i], CHAR_CLASS_LOWER);
    char_class_count += char_in_class(password[i], CHAR_CLASS_UPPER);
    char_class_count += char_in_class(password[i], CHAR_CLASS_DIGIT);
    char_class_count += char_in_class(password[i], CHAR_CLASS_SPECIAL);
  }
  if (char_class_count < MIN_CHAR_CLASS_COUNT) {
    return 0;
  }

  // Check if the password contains more than the maximum number of consecutive characters
  int consecutive_char_count = 0;
  for (int i = 0; i < length - 1; i++) {
    if (password[i] == password[i + 1]) {
      consecutive_char_count++;
    } else {
      consecutive_char_count = 0;
    }
    if (consecutive_char_count >= MAX_CONSECUTIVE_CHARACTERS) {
      return 0;
    }
  }

  // Check if the password contains more than the maximum number of repeated characters
  int repeated_char_count = 0;
  for (int i = 0; i < length - 1; i++) {
    if (password[i] == password[i + 1]) {
      repeated_char_count++;
    } else {
      repeated_char_count = 0;
    }
    if (repeated_char_count >= MAX_REPEATED_CHARACTERS) {
      return 0;
    }
  }

  // If all checks pass, the password is valid
  return 1;
}

// Function to calculate the strength of a password
int get_password_strength(char *password) {
  int length = strlen(password);

  // Check if the password is valid
  if (!is_valid_password(password)) {
    return PASSWORD_STRENGTH_WEAK;
  }

  // Check if the password is strong
  int strength = PASSWORD_STRENGTH_MEDIUM;
  if (length >= 12 && char_in_class(password[0], CHAR_CLASS_SPECIAL)) {
    strength = PASSWORD_STRENGTH_STRONG;
  }

  return strength;
}

// Function to test the password strength checker
void test_password_strength_checker() {
  char *passwords[] = {"password", "Password123", "12345678", "!@#$%^&*()_+=-", "password12345", "Password12345!", "aaaaaaaaaa", "1111111111", "!!!!!!!!!!!!", "passwordpassword"};
  int strengths[] = {PASSWORD_STRENGTH_WEAK, PASSWORD_STRENGTH_MEDIUM, PASSWORD_STRENGTH_WEAK, PASSWORD_STRENGTH_STRONG, PASSWORD_STRENGTH_MEDIUM, PASSWORD_STRENGTH_STRONG, PASSWORD_STRENGTH_WEAK, PASSWORD_STRENGTH_WEAK, PASSWORD_STRENGTH_WEAK, PASSWORD_STRENGTH_WEAK};

  for (int i = 0; i < 10; i++) {
    int strength = get_password_strength(passwords[i]);
    if (strength != strengths[i]) {
      printf("Error: Password strength for '%s' is incorrect. Expected %d, got %d.\n", passwords[i], strengths[i], strength);
    }
  }
}

int main() {
  test_password_strength_checker();

  return 0;
}