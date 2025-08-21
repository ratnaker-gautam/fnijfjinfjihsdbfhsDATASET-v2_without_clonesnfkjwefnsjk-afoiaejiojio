//GEMINI-pro DATASET v1.0 Category: Password Strength Checker ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to check if the password is strong
int check_password_strength(char *password) {
  int strength = 0;

  // Check the length of the password
  if (strlen(password) < 8) {
    strength++; // Weak password
  }

  // Check if the password contains at least one uppercase letter
  int has_uppercase = 0;
  for (int i = 0; i < strlen(password); i++) {
    if (password[i] >= 'A' && password[i] <= 'Z') {
      has_uppercase = 1;
      break;
    }
  }
  if (!has_uppercase) {
    strength++; // Weak password
  }

  // Check if the password contains at least one lowercase letter
  int has_lowercase = 0;
  for (int i = 0; i < strlen(password); i++) {
    if (password[i] >= 'a' && password[i] <= 'z') {
      has_lowercase = 1;
      break;
    }
  }
  if (!has_lowercase) {
    strength++; // Weak password
  }

  // Check if the password contains at least one digit
  int has_digit = 0;
  for (int i = 0; i < strlen(password); i++) {
    if (password[i] >= '0' && password[i] <= '9') {
      has_digit = 1;
      break;
    }
  }
  if (!has_digit) {
    strength++; // Weak password
  }

  // Check if the password contains at least one special character
  int has_special_character = 0;
  for (int i = 0; i < strlen(password); i++) {
    if (password[i] == '!' || password[i] == '@' || password[i] == '#' ||
        password[i] == '$' || password[i] == '%' || password[i] == '^' ||
        password[i] == '&' || password[i] == '*' || password[i] == '(' ||
        password[i] == ')') {
      has_special_character = 1;
      break;
    }
  }
  if (!has_special_character) {
    strength++; // Weak password
  }

  // Return the strength of the password
  return strength;
}

// Function to test the password strength checker
void test_password_strength_checker() {
  // Test weak passwords
  printf("Weak password: %d\n", check_password_strength("12345"));
  printf("Weak password: %d\n", check_password_strength("password"));
  printf("Weak password: %d\n", check_password_strength("ABCD"));
  printf("Weak password: %d\n", check_password_strength("abcde"));
  printf("Weak password: %d\n", check_password_strength("123456"));

  // Test strong passwords
  printf("Strong password: %d\n", check_password_strength("Password123!"));
  printf("Strong password: %d\n", check_password_strength("12345PASSWORD!"));
  printf("Strong password: %d\n", check_password_strength("abcdef123!"));
  printf("Strong password: %d\n", check_password_strength("!@#$%^&*()123"));

  // Test length only passwords
  printf("Weak password: %d\n", check_password_strength("1234"));
  printf("Weak password: %d\n", check_password_strength("abcde"));
  printf("Weak password: %d\n", check_password_strength("1234567"));

  // Test mixed passwords
  printf("Weak password: %d\n", check_password_strength("12345password"));
  printf("Strong password: %d\n", check_password_strength("Password123abc!"));
  printf("Strong password: %d\n", check_password_strength("12345Password!abcde"));

  // Test edge cases
  printf("Weak password: %d\n", check_password_strength(""));
  printf("Weak password: %d\n", check_password_strength(" "));
  printf("Strong password: %d\n", check_password_strength("password123!@#"));
}

// Main function
int main() {
  test_password_strength_checker();

  return 0;
}