//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Function to check if a character is a letter
bool isLetter(char c) {
  return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

// Function to check if a character is a number
bool isNumber(char c) {
  return (c >= '0' && c <= '9');
}

// Function to check if a character is a special character
bool isSpecialChar(char c) {
  return c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '^' || c == '&' || c == '*' || c == '(' || c == ')';
}

// Function to check if a password is strong
bool isStrongPassword(char *password) {
  int length = strlen(password);
  int numLetters = 0;
  int numNumbers = 0;
  int numSpecialChars = 0;

  for (int i = 0; i < length; i++) {
    char c = password[i];
    if (isLetter(c)) {
      numLetters++;
    } else if (isNumber(c)) {
      numNumbers++;
    } else if (isSpecialChar(c)) {
      numSpecialChars++;
    }
  }

  return numLetters >= 2 && numNumbers >= 2 && numSpecialChars >= 2 && length >= 8;
}

int main() {
  char password[20];
  printf("Enter a password: ");
  fgets(password, 20, stdin);

  if (isStrongPassword(password)) {
    printf("Strong password!\n");
  } else {
    printf("Weak password!\n");
  }

  return 0;
}