//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: protected
/*
 * C Password Strength Checker
 * Checks the strength of a password and returns a score
 */

#include <stdio.h>
#include <string.h>

// Function to check the strength of a password
int check_password(const char *password) {
  // Declare variables
  int score = 0;
  int len = strlen(password);

  // Check if password is longer than 8 characters
  if (len >= 8) {
    score++;
  }

  // Check if password contains a digit
  if (strchr(password, '0') || strchr(password, '1') || strchr(password, '2') ||
      strchr(password, '3') || strchr(password, '4') || strchr(password, '5') ||
      strchr(password, '6') || strchr(password, '7') || strchr(password, '8') ||
      strchr(password, '9')) {
    score++;
  }

  // Check if password contains a special character
  if (strchr(password, '!') || strchr(password, '@') || strchr(password, '#') ||
      strchr(password, '$') || strchr(password, '%') || strchr(password, '^') ||
      strchr(password, '&') || strchr(password, '*') || strchr(password, '(') ||
      strchr(password, ')') || strchr(password, '-') || strchr(password, '_') ||
      strchr(password, '+') || strchr(password, '=') || strchr(password, '{') ||
      strchr(password, '}') || strchr(password, '[') || strchr(password, ']') ||
      strchr(password, '|') || strchr(password, ':') || strchr(password, ';') ||
      strchr(password, '"') || strchr(password, '\'') || strchr(password, '<') ||
      strchr(password, '>') || strchr(password, ',')) {
    score++;
  }

  // Check if password contains a letter
  if (strchr(password, 'a') || strchr(password, 'b') || strchr(password, 'c') ||
      strchr(password, 'd') || strchr(password, 'e') || strchr(password, 'f') ||
      strchr(password, 'g') || strchr(password, 'h') || strchr(password, 'i') ||
      strchr(password, 'j') || strchr(password, 'k') || strchr(password, 'l') ||
      strchr(password, 'm') || strchr(password, 'n') || strchr(password, 'o') ||
      strchr(password, 'p') || strchr(password, 'q') || strchr(password, 'r') ||
      strchr(password, 's') || strchr(password, 't') || strchr(password, 'u') ||
      strchr(password, 'v') || strchr(password, 'w') || strchr(password, 'x') ||
      strchr(password, 'y') || strchr(password, 'z')) {
    score++;
  }

  // Check if password contains an uppercase letter
  if (strchr(password, 'A') || strchr(password, 'B') || strchr(password, 'C') ||
      strchr(password, 'D') || strchr(password, 'E') || strchr(password, 'F') ||
      strchr(password, 'G') || strchr(password, 'H') || strchr(password, 'I') ||
      strchr(password, 'J') || strchr(password, 'K') || strchr(password, 'L') ||
      strchr(password, 'M') || strchr(password, 'N') || strchr(password, 'O') ||
      strchr(password, 'P') || strchr(password, 'Q') || strchr(password, 'R') ||
      strchr(password, 'S') || strchr(password, 'T') || strchr(password, 'U') ||
      strchr(password, 'V') || strchr(password, 'W') || strchr(password, 'X') ||
      strchr(password, 'Y') || strchr(password, 'Z')) {
    score++;
  }

  // Return the score
  return score;
}

// Function to check the password strength and print a message
void check_password_strength(const char *password) {
  // Get the score
  int score = check_password(password);

  // Print a message based on the score
  if (score == 0) {
    printf("Your password is too weak.\n");
  } else if (score == 1) {
    printf("Your password is weak.\n");
  } else if (score == 2) {
    printf("Your password is medium.\n");
  } else if (score == 3) {
    printf("Your password is strong.\n");
  } else {
    printf("Your password is very strong.\n");
  }
}

int main() {
  // Get the password from the user
  char password[256];
  printf("Enter your password: ");
  fgets(password, sizeof(password), stdin);

  // Check the password strength and print a message
  check_password_strength(password);

  return 0;
}