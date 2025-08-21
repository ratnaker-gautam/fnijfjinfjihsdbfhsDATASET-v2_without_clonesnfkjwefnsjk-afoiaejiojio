//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASSWORD_LENGTH 1024

char *generate_random_string(int length) {
  char *str = malloc(length);
  for (int i = 0; i < length; i++) {
    str[i] = rand() % 32 + 32;
  }
  return str;
}

int main() {
  char password[MAX_PASSWORD_LENGTH];
  printf("Enter a password: ");
  fgets(password, MAX_PASSWORD_LENGTH, stdin);

  int strength = check_password_strength(password);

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
  int has_upper = 0, has_lower = 0, has_number = 0, has_symbol = 0;

  for (int i = 0; i < length; i++) {
    if (isupper(password[i])) {
      has_upper = 1;
    } else if (islower(password[i])) {
      has_lower = 1;
    } else if (isdigit(password[i])) {
      has_number = 1;
    } else if (ispunct(password[i])) {
      has_symbol = 1;
    }
  }

  return length - (has_upper + has_lower + has_number + has_symbol) * 2;
}