//GEMINI-pro DATASET v1.0 Category: Password Strength Checker ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the strength of a password
int calculatePasswordStrength(char* password) {
  int strength = 0;

  // Check the length of the password
  if (strlen(password) < 8) {
    strength += 1;
  } else if (strlen(password) >= 8 && strlen(password) < 12) {
    strength += 2;
  } else if (strlen(password) >= 12) {
    strength += 3;
  }

  // Check for uppercase letters
  int hasUppercase = 0;
  for (int i = 0; i < strlen(password); i++) {
    if (password[i] >= 'A' && password[i] <= 'Z') {
      hasUppercase = 1;
      break;
    }
  }
  if (hasUppercase) {
    strength += 1;
  }

  // Check for lowercase letters
  int hasLowercase = 0;
  for (int i = 0; i < strlen(password); i++) {
    if (password[i] >= 'a' && password[i] <= 'z') {
      hasLowercase = 1;
      break;
    }
  }
  if (hasLowercase) {
    strength += 1;
  }

  // Check for digits
  int hasDigit = 0;
  for (int i = 0; i < strlen(password); i++) {
    if (password[i] >= '0' && password[i] <= '9') {
      hasDigit = 1;
      break;
    }
  }
  if (hasDigit) {
    strength += 1;
  }

  // Check for special characters
  int hasSpecialCharacter = 0;
  for (int i = 0; i < strlen(password); i++) {
    if (password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%') {
      hasSpecialCharacter = 1;
      break;
    }
  }
  if (hasSpecialCharacter) {
    strength += 1;
  }

  return strength;
}

// Function to print the strength of a password
void printPasswordStrength(int strength) {
  switch (strength) {
    case 1:
      printf("Weak");
      break;
    case 2:
      printf("Fair");
      break;
    case 3:
      printf("Good");
      break;
    case 4:
      printf("Strong");
      break;
    case 5:
      printf("Excellent");
      break;
  }
}

int main() {
  // Get the password from the user
  char password[100];
  printf("Enter your password: ");
  scanf("%s", password);

  // Calculate the strength of the password
  int strength = calculatePasswordStrength(password);

  // Print the strength of the password
  printf("Your password strength is: ");
  printPasswordStrength(strength);

  return 0;
}