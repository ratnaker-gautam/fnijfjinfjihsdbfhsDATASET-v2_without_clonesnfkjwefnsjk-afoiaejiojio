//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main()
{
  char password[256] = "";
  int strength = 0;

  printf("Enter a password: ");
  scanf("%s", password);

  // Check for minimum length
  if (strlen(password) < 8)
  {
    strength = 1;
    printf("Password too short. Minimum 8 characters required.\n");
  }

  // Check for uppercase letter
  if (strchr(password, 'A') || strchr(password, 'B') || strchr(password, 'C') ||
    strchr(password, 'D') || strchr(password, 'E') || strchr(password, 'F') ||
    strchr(password, 'G') || strchr(password, 'H') || strchr(password, 'I') ||
    strchr(password, 'J') || strchr(password, 'K') || strchr(password, 'L') ||
    strchr(password, 'M') || strchr(password, 'N') || strchr(password, 'O') ||
    strchr(password, 'P') || strchr(password, 'Q') || strchr(password, 'R') ||
    strchr(password, 'S') || strchr(password, 'T') || strchr(password, 'U') ||
    strchr(password, 'V') || strchr(password, 'W') || strchr(password, 'X') ||
    strchr(password, 'Y') || strchr(password, 'Z'))
  {
    strength = 2;
    printf("Password lacks upper case letter.\n");
  }

  // Check for number
  if (strchr(password, '0') || strchr(password, '1') || strchr(password, '2') ||
    strchr(password, '3') || strchr(password, '4') || strchr(password, '5') ||
    strchr(password, '6') || strchr(password, '7') || strchr(password, '8') ||
    strchr(password, '9'))
  {
    strength = 3;
    printf("Password lacks number.\n");
  }

  // Check for special character
  if (strchr(password, '$') || strchr(password, '%') || strchr(password, '&') ||
    strchr(password, '*') || strchr(password, '(') || strchr(password, ')') ||
    strchr(password, '+') || strchr(password, '-') || strchr(password, '/') ||
    strchr(password, '\\') || strchr(password, '^') || strchr(password, '_') ||
    strchr(password, '`') || strchr(password, '|'))
  {
    strength = 4;
    printf("Password lacks special character.\n");
  }

  // Calculate strength percentage
  strength = strength * 25;

  // Print strength level
  printf("Password strength: %d%%", strength);

  return 0;
}