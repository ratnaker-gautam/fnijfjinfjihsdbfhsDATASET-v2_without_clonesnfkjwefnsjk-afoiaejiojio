//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: enthusiastic
#include <stdio.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 100

void print_password_strength(const char *password) {
  int length = strlen(password);
  int uppercase = 0, lowercase = 0, numbers = 0, symbols = 0;

  for (int i = 0; i < length; i++) {
    char c = password[i];
    if (c >= 'A' && c <= 'Z') {
      uppercase++;
    } else if (c >= 'a' && c <= 'z') {
      lowercase++;
    } else if (c >= '0' && c <= '9') {
      numbers++;
    } else {
      symbols++;
    }
  }

  if (length >= 8) {
    printf("Your password is strong! It has at least 8 characters.\n");
  } else {
    printf("Your password is weak. It should have at least 8 characters.\n");
  }

  if (uppercase > 0) {
    printf("Your password has uppercase letters.\n");
  } else {
    printf("Your password does not have uppercase letters.\n");
  }

  if (lowercase > 0) {
    printf("Your password has lowercase letters.\n");
  } else {
    printf("Your password does not have lowercase letters.\n");
  }

  if (numbers > 0) {
    printf("Your password has numbers.\n");
  } else {
    printf("Your password does not have numbers.\n");
  }

  if (symbols > 0) {
    printf("Your password has symbols.\n");
  } else {
    printf("Your password does not have symbols.\n");
  }
}

int main() {
  char password[MAX_PASSWORD_LENGTH];
  printf("Enter your password: ");
  fgets(password, MAX_PASSWORD_LENGTH, stdin);
  print_password_strength(password);
  return 0;
}