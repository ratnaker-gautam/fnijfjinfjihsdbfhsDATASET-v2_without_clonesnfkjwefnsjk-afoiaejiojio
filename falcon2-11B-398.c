//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: paranoid
#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

// Check if a character is a special character
bool isSpecialChar(char c) {
  switch(c) {
    case '!':
    case '@':
    case '#':
    case '$':
    case '%':
    case '^':
    case '&':
    case '*':
    case '(':
    case ')':
    case '|':
    case '~':
      return true;
    default:
      return false;
  }
}

// Check if a password is strong
bool isStrong(const char* password) {
  if(strlen(password) < 8) {
    return false;
  }
  for(size_t i = 0; i < strlen(password); i++) {
    if(!isSpecialChar(password[i])) {
      return false;
    }
  }
  return true;
}

int main() {
  char password[100];
  printf("Enter password: ");
  fgets(password, sizeof(password), stdin);
  if(isStrong(password)) {
    printf("Strong password.\n");
  } else {
    printf("Weak password.\n");
  }
  return 0;
}