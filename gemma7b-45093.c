//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: scalable
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASSWORD_LENGTH 255

int main() {
  char password[MAX_PASSWORD_LENGTH];

  // Get the password from the user
  printf("Enter a password: ");
  fgets(password, MAX_PASSWORD_LENGTH, stdin);

  // Check the password strength
  int strength = check_password_strength(password);

  // Print the password strength
  switch (strength) {
    case 0:
      printf("Password is very weak.\n");
      break;
    case 1:
      printf("Password is weak.\n");
      break;
    case 2:
      printf("Password is moderate.\n");
      break;
    case 3:
      printf("Password is strong.\n");
      break;
    case 4:
      printf("Password is very strong.\n");
      break;
  }

  return 0;
}

int check_password_strength(char *password) {
  int length = strlen(password);
  int has_numbers = 0;
  int has_letters = 0;
  int has_symbols = 0;

  // Check for numbers
  for (int i = 0; i < length; i++) {
    if (password[i] >= '0' && password[i] <= '9') {
      has_numbers = 1;
    }
  }

  // Check for letters
  for (int i = 0; i < length; i++) {
    if (password[i] >= 'a' && password[i] <= 'z') {
      has_letters = 1;
    }
  }

  // Check for symbols
  for (int i = 0; i < length; i++) {
    if (password[i] >= '!' && password[i] <= '~') {
      has_symbols = 1;
    }
  }

  // Calculate the password strength
  int strength = 0;
  if (has_numbers) strength++;
  if (has_letters) strength++;
  if (has_symbols) strength++;

  return strength;
}