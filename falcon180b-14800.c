//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: lively
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main() {
  char password[100];
  int length, uppercase = 0, lowercase = 0, digit = 0, special = 0, strength = 0;

  printf("Enter a password: ");
  fgets(password, sizeof(password), stdin);
  length = strlen(password);

  // Check for uppercase letters
  for (int i = 0; i < length; i++) {
    if (isupper(password[i])) {
      uppercase = 1;
      break;
    }
  }

  // Check for lowercase letters
  for (int i = 0; i < length; i++) {
    if (islower(password[i])) {
      lowercase = 1;
      break;
    }
  }

  // Check for digits
  for (int i = 0; i < length; i++) {
    if (isdigit(password[i])) {
      digit = 1;
      break;
    }
  }

  // Check for special characters
  for (int i = 0; i < length; i++) {
    if (!isalnum(password[i])) {
      special = 1;
      break;
    }
  }

  // Calculate password strength
  if (length < 8) {
    printf("Weak\n");
    strength = 1;
  } else if (length >= 8 && length < 12) {
    printf("Moderate\n");
    strength = 2;
  } else if (length >= 12) {
    if (uppercase && lowercase && digit && special) {
      printf("Strong\n");
      strength = 3;
    } else if (uppercase && lowercase && digit) {
      printf("Good\n");
      strength = 2;
    } else if (uppercase && lowercase) {
      printf("Fair\n");
      strength = 1;
    } else {
      printf("Weak\n");
      strength = 1;
    }
  }

  return 0;
}