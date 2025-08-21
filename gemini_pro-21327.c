//GEMINI-pro DATASET v1.0 Category: Password Strength Checker ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MIN_LEN 8
#define MAX_LEN 128

int main() {
  char password[MAX_LEN + 1];
  int strength = 0;

  // Get the password from the user.
  printf("Enter your password, survivor:\n");
  fgets(password, MAX_LEN + 1, stdin);
  password[strcspn(password, "\n")] = 0; // Remove the newline character.

  // Check the length of the password.
  if (strlen(password) < MIN_LEN) {
    printf("Your password is too short. It must be at least %d characters long.\n", MIN_LEN);
  } else {
    strength++;
  }

  // Check for uppercase letters.
  int has_upper = 0;
  for (int i = 0; i < strlen(password); i++) {
    if (password[i] >= 'A' && password[i] <= 'Z') {
      has_upper = 1;
      break;
    }
  }
  if (has_upper) {
    strength++;
  }

  // Check for lowercase letters.
  int has_lower = 0;
  for (int i = 0; i < strlen(password); i++) {
    if (password[i] >= 'a' && password[i] <= 'z') {
      has_lower = 1;
      break;
    }
  }
  if (has_lower) {
    strength++;
  }

  // Check for numbers.
  int has_number = 0;
  for (int i = 0; i < strlen(password); i++) {
    if (password[i] >= '0' && password[i] <= '9') {
      has_number = 1;
      break;
    }
  }
  if (has_number) {
    strength++;
  }

  // Check for special characters.
  int has_special = 0;
  for (int i = 0; i < strlen(password); i++) {
    if (password[i] >= 32 && password[i] <= 47) {
      has_special = 1;
      break;
    } else if (password[i] >= 58 && password[i] <= 64) {
      has_special = 1;
      break;
    } else if (password[i] >= 91 && password[i] <= 96) {
      has_special = 1;
      break;
    } else if (password[i] >= 123 && password[i] <= 126) {
      has_special = 1;
      break;
    }
  }
  if (has_special) {
    strength++;
  }

  // Print the password strength.
  switch (strength) {
    case 0:
      printf("Your password is weak as a radroach.\n");
      break;
    case 1:
      printf("Your password is about as strong as a ghoul.\n");
      break;
    case 2:
      printf("Your password is as strong as a super mutant.\n");
      break;
    case 3:
      printf("Your password is as strong as a deathclaw.\n");
      break;
    case 4:
      printf("Your password is as strong as a power armor.\n");
      break;
    case 5:
      printf("Your password is as strong as a nuclear warhead.\n");
      break;
    default:
      printf("Your password is off the charts! It's stronger than the Brotherhood of Steel.\n");
      break;
  }

  return 0;
}