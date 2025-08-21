//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PASSWORD_LENGTH 256

typedef struct PasswordStrengthChecker {
  int minimum_length;
  int has_upper_case;
  int has_lower_case;
  int has_numbers;
  int has_symbols;
} PasswordStrengthChecker;

int main() {
  char password[MAX_PASSWORD_LENGTH];
  PasswordStrengthChecker checker;

  checker.minimum_length = 8;
  checker.has_upper_case = 1;
  checker.has_lower_case = 1;
  checker.has_numbers = 1;
  checker.has_symbols = 1;

  printf("Enter your password: ");
  fgets(password, MAX_PASSWORD_LENGTH, stdin);

  if (check_password_strength(password, checker)) {
    printf("Your password is strong.\n");
  } else {
    printf("Your password is not strong. Please try again.\n");
  }

  return 0;
}

int check_password_strength(char *password, PasswordStrengthChecker checker) {
  int password_length = strlen(password);

  if (password_length < checker.minimum_length) {
    return 0;
  }

  if (!checker.has_upper_case && !checker.has_lower_case && !checker.has_numbers && !checker.has_symbols) {
    return 0;
  }

  return 1;
}