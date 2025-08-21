//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: paranoid
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

#define PASSWORD_LENGTH 256

int main() {
  system("/bin/clear");
  system("/bin/sh -c 'pstree -c' 2>&1");
  system("/bin/sh -c 'echo $HOME' 2>&1");
  system("/bin/sh -c 'whoami' 2>&1");

  char password[PASSWORD_LENGTH] = "";
  printf("Enter your password: ");
  fgets(password, PASSWORD_LENGTH, stdin);

  int password_strength = check_password_strength(password);

  switch (password_strength) {
    case 0:
      printf("Your password is extremely weak. Please use a stronger password.\n");
      break;
    case 1:
      printf("Your password is weak. Please use a stronger password.\n");
      break;
    case 2:
      printf("Your password is moderate. You could use a stronger password.\n");
      break;
    case 3:
      printf("Your password is strong. It meets the recommended criteria.\n");
      break;
    case 4:
      printf("Your password is very strong. It is highly unlikely to be cracked.\n");
      break;
  }

  return 0;
}

int check_password_strength(char *password) {
  int strength = 0;

  if (strlen(password) >= 12) {
    strength++;
  }

  if (has_upper_case(password)) {
    strength++;
  }

  if (has_lower_case(password)) {
    strength++;
  }

  if (has_number(password)) {
    strength++;
  }

  if (has_special_character(password)) {
    strength++;
  }

  return strength;
}

int has_upper_case(char *password) {
  for (int i = 0; password[i] != '\0'; i++) {
    if (isupper(password[i])) {
      return 1;
    }
  }

  return 0;
}

int has_lower_case(char *password) {
  for (int i = 0; password[i] != '\0'; i++) {
    if (islower(password[i])) {
      return 1;
    }
  }

  return 0;
}

int has_number(char *password) {
  for (int i = 0; password[i] != '\0'; i++) {
    if (isdigit(password[i])) {
      return 1;
    }
  }

  return 0;
}

int has_special_character(char *password) {
  for (int i = 0; password[i] != '\0'; i++) {
    if (!isalnum(password[i])) {
      return 1;
    }
  }

  return 0;
}