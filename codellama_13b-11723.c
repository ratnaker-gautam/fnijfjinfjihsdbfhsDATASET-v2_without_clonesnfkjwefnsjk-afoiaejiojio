//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: Sherlock Holmes
/*
 * A unique C Password Strength Checker example program in a Sherlock Holmes style
 *
 * This program takes a password as input and checks its strength using a series of
 * checks. It then provides a score based on the strength of the password.
 */

#include <stdio.h>
#include <string.h>

int main() {
  char password[100];
  int score = 0;

  printf("Enter a password: ");
  fgets(password, 100, stdin);

  // Check 1: Length
  if (strlen(password) < 8) {
    printf("Password too short\n");
  } else {
    score++;
  }

  // Check 2: Uppercase
  if (strchr(password, 'A') == NULL &&
      strchr(password, 'B') == NULL &&
      strchr(password, 'C') == NULL &&
      strchr(password, 'D') == NULL &&
      strchr(password, 'E') == NULL &&
      strchr(password, 'F') == NULL &&
      strchr(password, 'G') == NULL &&
      strchr(password, 'H') == NULL &&
      strchr(password, 'I') == NULL &&
      strchr(password, 'J') == NULL &&
      strchr(password, 'K') == NULL &&
      strchr(password, 'L') == NULL &&
      strchr(password, 'M') == NULL &&
      strchr(password, 'N') == NULL &&
      strchr(password, 'O') == NULL &&
      strchr(password, 'P') == NULL &&
      strchr(password, 'Q') == NULL &&
      strchr(password, 'R') == NULL &&
      strchr(password, 'S') == NULL &&
      strchr(password, 'T') == NULL &&
      strchr(password, 'U') == NULL &&
      strchr(password, 'V') == NULL &&
      strchr(password, 'W') == NULL &&
      strchr(password, 'X') == NULL &&
      strchr(password, 'Y') == NULL &&
      strchr(password, 'Z') == NULL) {
    printf("No uppercase letters found\n");
  } else {
    score++;
  }

  // Check 3: Lowercase
  if (strchr(password, 'a') == NULL &&
      strchr(password, 'b') == NULL &&
      strchr(password, 'c') == NULL &&
      strchr(password, 'd') == NULL &&
      strchr(password, 'e') == NULL &&
      strchr(password, 'f') == NULL &&
      strchr(password, 'g') == NULL &&
      strchr(password, 'h') == NULL &&
      strchr(password, 'i') == NULL &&
      strchr(password, 'j') == NULL &&
      strchr(password, 'k') == NULL &&
      strchr(password, 'l') == NULL &&
      strchr(password, 'm') == NULL &&
      strchr(password, 'n') == NULL &&
      strchr(password, 'o') == NULL &&
      strchr(password, 'p') == NULL &&
      strchr(password, 'q') == NULL &&
      strchr(password, 'r') == NULL &&
      strchr(password, 's') == NULL &&
      strchr(password, 't') == NULL &&
      strchr(password, 'u') == NULL &&
      strchr(password, 'v') == NULL &&
      strchr(password, 'w') == NULL &&
      strchr(password, 'x') == NULL &&
      strchr(password, 'y') == NULL &&
      strchr(password, 'z') == NULL) {
    printf("No lowercase letters found\n");
  } else {
    score++;
  }

  // Check 4: Number
  if (strchr(password, '0') == NULL &&
      strchr(password, '1') == NULL &&
      strchr(password, '2') == NULL &&
      strchr(password, '3') == NULL &&
      strchr(password, '4') == NULL &&
      strchr(password, '5') == NULL &&
      strchr(password, '6') == NULL &&
      strchr(password, '7') == NULL &&
      strchr(password, '8') == NULL &&
      strchr(password, '9') == NULL) {
    printf("No numbers found\n");
  } else {
    score++;
  }

  // Check 5: Special character
  if (strchr(password, '!') == NULL &&
      strchr(password, '@') == NULL &&
      strchr(password, '#') == NULL &&
      strchr(password, '$') == NULL &&
      strchr(password, '%') == NULL &&
      strchr(password, '^') == NULL &&
      strchr(password, '&') == NULL &&
      strchr(password, '*') == NULL &&
      strchr(password, '(') == NULL &&
      strchr(password, ')') == NULL &&
      strchr(password, '-') == NULL &&
      strchr(password, '_') == NULL &&
      strchr(password, '+') == NULL &&
      strchr(password, '=') == NULL &&
      strchr(password, '[') == NULL &&
      strchr(password, ']') == NULL &&
      strchr(password, '{') == NULL &&
      strchr(password, '}') == NULL &&
      strchr(password, '|') == NULL &&
      strchr(password, '\\') == NULL &&
      strchr(password, '/') == NULL &&
      strchr(password, ';') == NULL &&
      strchr(password, ':') == NULL &&
      strchr(password, '\'') == NULL &&
      strchr(password, '"') == NULL &&
      strchr(password, ',') == NULL &&
      strchr(password, '<') == NULL &&
      strchr(password, '>') == NULL &&
      strchr(password, '.') == NULL &&
      strchr(password, '?') == NULL) {
    printf("No special characters found\n");
  } else {
    score++;
  }

  printf("Password strength: %d\n", score);

  return 0;
}