//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

int main() {
  system("clear");

  char password[256] = "";
  printf("Enter a password: ");
  fgets(password, 256, stdin);

  int password_strength = check_password_strength(password);

  switch (password_strength) {
    case 0:
      printf("Your password is very weak. Please use a stronger password.\n");
      break;
    case 1:
      printf("Your password is weak. Please use a stronger password.\n");
      break;
    case 2:
      printf("Your password is moderate. It could be stronger.\n");
      break;
    case 3:
      printf("Your password is strong. It meets all the criteria.\n");
      break;
  }

  return 0;
}

int check_password_strength(char *password) {
  int password_strength = 0;
  int length = strlen(password);

  if (length >= 8) {
    password_strength++;
  }

  if (has_upper_case(password)) {
    password_strength++;
  }

  if (has_number(password)) {
    password_strength++;
  }

  if (has_special_character(password)) {
    password_strength++;
  }

  return password_strength;
}

int has_upper_case(char *password) {
  for (int i = 0; i < strlen(password); i++) {
    if (isupper(password[i])) {
      return 1;
    }
  }

  return 0;
}

int has_number(char *password) {
  for (int i = 0; i < strlen(password); i++) {
    if (isdigit(password[i])) {
      return 1;
    }
  }

  return 0;
}

int has_special_character(char *password) {
  for (int i = 0; i < strlen(password); i++) {
    if (!isalnum(password[i])) {
      return 1;
    }
  }

  return 0;
}