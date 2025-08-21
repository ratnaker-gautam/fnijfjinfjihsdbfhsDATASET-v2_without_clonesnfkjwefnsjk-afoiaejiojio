//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: scalable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 255

int main() {
  char password[MAX_PASSWORD_LENGTH];

  printf("Enter a password: ");
  fgets(password, MAX_PASSWORD_LENGTH, stdin);

  int password_strength = check_password_strength(password);

  switch (password_strength) {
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
  int password_length = strlen(password);
  int has_numbers = 0;
  int has_letters = 0;
  int has_symbols = 0;

  for (int i = 0; i < password_length; i++) {
    if (password[i] >= '0' && password[i] <= '9') {
      has_numbers = 1;
    } else if (password[i] >= 'a' && password[i] <= 'z') {
      has_letters = 1;
    } else if (password[i] >= '!' && password[i] <= '~') {
      has_symbols = 1;
    }
  }

  if (password_length < 8) {
    return 0;
  } else if (has_numbers && has_letters) {
    return 3;
  } else if (has_numbers || has_letters) {
    return 2;
  } else {
    return 1;
  }
}