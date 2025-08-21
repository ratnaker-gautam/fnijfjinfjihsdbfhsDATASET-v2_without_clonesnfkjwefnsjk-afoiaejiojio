//GEMINI-pro DATASET v1.0 Category: Password Strength Checker ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
  char password[MAX_PASSWORD_LENGTH];
  int passwordStrength;

  printf("Enter your password: ");
  scanf("%s", password);

  passwordStrength = 0;

  if (strlen(password) < 8) {
    passwordStrength += 1;
  }

  if (strlen(password) >= 8 && strlen(password) < 12) {
    passwordStrength += 2;
  }

  if (strlen(password) >= 12) {
    passwordStrength += 3;
  }

  if (strchr(password, '!') || strchr(password, '@') || strchr(password, '#') || strchr(password, '$') || strchr(password, '%') || strchr(password, '^') || strchr(password, '&') || strchr(password, '*')) {
    passwordStrength += 1;
  }

  if (strchr(password, 'A') || strchr(password, 'B') || strchr(password, 'C') || strchr(password, 'D') || strchr(password, 'E') || strchr(password, 'F') || strchr(password, 'G') || strchr(password, 'H') || strchr(password, 'I') || strchr(password, 'J') || strchr(password, 'K') || strchr(password, 'L') || strchr(password, 'M') || strchr(password, 'N') || strchr(password, 'O') || strchr(password, 'P') || strchr(password, 'Q') || strchr(password, 'R') || strchr(password, 'S') || strchr(password, 'T') || strchr(password, 'U') || strchr(password, 'V') || strchr(password, 'W') || strchr(password, 'X') || strchr(password, 'Y') || strchr(password, 'Z')) {
    passwordStrength += 1;
  }

  if (strchr(password, 'a') || strchr(password, 'b') || strchr(password, 'c') || strchr(password, 'd') || strchr(password, 'e') || strchr(password, 'f') || strchr(password, 'g') || strchr(password, 'h') || strchr(password, 'i') || strchr(password, 'j') || strchr(password, 'k') || strchr(password, 'l') || strchr(password, 'm') || strchr(password, 'n') || strchr(password, 'o') || strchr(password, 'p') || strchr(password, 'q') || strchr(password, 'r') || strchr(password, 's') || strchr(password, 't') || strchr(password, 'u') || strchr(password, 'v') || strchr(password, 'w') || strchr(password, 'x') || strchr(password, 'y') || strchr(password, 'z')) {
    passwordStrength += 1;
  }

  if (strchr(password, '0') || strchr(password, '1') || strchr(password, '2') || strchr(password, '3') || strchr(password, '4') || strchr(password, '5') || strchr(password, '6') || strchr(password, '7') || strchr(password, '8') || strchr(password, '9')) {
    passwordStrength += 1;
  }

  switch (passwordStrength) {
    case 1:
      printf("Your password is weak.\n");
      break;
    case 2:
      printf("Your password is fair.\n");
      break;
    case 3:
      printf("Your password is good.\n");
      break;
    case 4:
      printf("Your password is strong.\n");
      break;
    case 5:
      printf("Your password is very strong.\n");
      break;
  }

  return 0;
}