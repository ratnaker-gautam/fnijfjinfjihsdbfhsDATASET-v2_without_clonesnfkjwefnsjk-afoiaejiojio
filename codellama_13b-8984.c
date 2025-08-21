//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: curious
// C Password Strength Checker
// Curious Style

#include <stdio.h>
#include <string.h>

// function to check password strength
int checkPassword(char *password) {
  int strength = 0;

  // check for at least one uppercase letter
  if (strchr(password, toupper(password[0]))) {
    strength++;
  }

  // check for at least one lowercase letter
  if (strchr(password, tolower(password[0]))) {
    strength++;
  }

  // check for at least one digit
  if (strchr(password, '0') || strchr(password, '1') || strchr(password, '2') ||
      strchr(password, '3') || strchr(password, '4') || strchr(password, '5') ||
      strchr(password, '6') || strchr(password, '7') || strchr(password, '8') ||
      strchr(password, '9')) {
    strength++;
  }

  // check for at least one special character
  if (strchr(password, '!') || strchr(password, '@') || strchr(password, '#') ||
      strchr(password, '$') || strchr(password, '%') || strchr(password, '^') ||
      strchr(password, '&') || strchr(password, '*') || strchr(password, '-') ||
      strchr(password, '+') || strchr(password, '=') || strchr(password, '?') ||
      strchr(password, '/') || strchr(password, '~') || strchr(password, '`') ||
      strchr(password, '(') || strchr(password, ')') || strchr(password, '{') ||
      strchr(password, '}') || strchr(password, '[')) {
    strength++;
  }

  // check for at least one non-alphanumeric character
  if (strchr(password, ' ') || strchr(password, '\n') || strchr(password, '\t') ||
      strchr(password, '\r') || strchr(password, '\v') || strchr(password, '\f')) {
    strength++;
  }

  // check for at least one password that is at least 8 characters long
  if (strlen(password) >= 8) {
    strength++;
  }

  return strength;
}

int main() {
  char password[100];

  printf("Enter your password: ");
  fgets(password, sizeof(password), stdin);

  int strength = checkPassword(password);

  if (strength == 0) {
    printf("Password is too weak!\n");
  } else if (strength == 1) {
    printf("Password is weak!\n");
  } else if (strength == 2) {
    printf("Password is good!\n");
  } else if (strength == 3) {
    printf("Password is strong!\n");
  } else if (strength == 4) {
    printf("Password is very strong!\n");
  } else {
    printf("Password is incredibly strong!\n");
  }

  return 0;
}