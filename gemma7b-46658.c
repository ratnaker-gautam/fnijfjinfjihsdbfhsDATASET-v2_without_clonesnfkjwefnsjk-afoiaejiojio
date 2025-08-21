//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <math.h>

#define MAX_PASS_LEN 1024

int main() {
  char password[MAX_PASS_LEN];
  printf("Enter a password: ");
  fgets(password, MAX_PASS_LEN, stdin);

  int password_strength = calculate_password_strength(password);

  switch (password_strength) {
    case 0:
      printf("Password strength: Weak\n");
      break;
    case 1:
      printf("Password strength: Moderate\n");
      break;
    case 2:
      printf("Password strength: Strong\n");
      break;
    case 3:
      printf("Password strength: Very Strong\n");
      break;
    default:
      printf("Invalid password strength\n");
  }

  return 0;
}

int calculate_password_strength(char *password) {
  int password_length = strlen(password);
  int has_numbers = 0;
  int has_letters = 0;
  int has_symbols = 0;

  for (int i = 0; i < password_length; i++) {
    if (isdigit(password[i])) {
      has_numbers = 1;
    } else if (islower(password[i]) || isupper(password[i])) {
      has_letters = 1;
    } else if (ispunct(password[i])) {
      has_symbols = 1;
    }
  }

  return 3 - (has_numbers ? 1 : 0) - (has_letters ? 1 : 0) - (has_symbols ? 1 : 0);
}