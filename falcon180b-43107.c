//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define PASSWORD_MIN_LENGTH 8
#define PASSWORD_MAX_LENGTH 32

#define PASSWORD_WEAK 1
#define PASSWORD_MEDIUM 2
#define PASSWORD_STRONG 3

int password_strength(const char* password) {
  int length = strlen(password);
  if (length < PASSWORD_MIN_LENGTH || length > PASSWORD_MAX_LENGTH) {
    return PASSWORD_WEAK;
  }

  int has_uppercase = 0;
  int has_lowercase = 0;
  int has_digit = 0;
  int has_special = 0;

  for (int i = 0; i < length; i++) {
    char c = tolower(password[i]);
    if (isalpha(c)) {
      if (isupper(c)) {
        has_uppercase = 1;
      } else {
        has_lowercase = 1;
      }
    } else if (isdigit(c)) {
      has_digit = 1;
    } else {
      has_special = 1;
    }
  }

  if (has_uppercase && has_lowercase && has_digit && has_special) {
    return PASSWORD_STRONG;
  } else if (has_uppercase || has_lowercase || has_digit || has_special) {
    return PASSWORD_MEDIUM;
  } else {
    return PASSWORD_WEAK;
  }
}

int main() {
  char password[PASSWORD_MAX_LENGTH + 1];
  printf("Enter password: ");
  fgets(password, sizeof(password), stdin);
  int strength = password_strength(password);

  switch (strength) {
    case PASSWORD_WEAK:
      printf("Weak password.\n");
      break;
    case PASSWORD_MEDIUM:
      printf("Medium password.\n");
      break;
    case PASSWORD_STRONG:
      printf("Strong password.\n");
      break;
  }

  return 0;
}