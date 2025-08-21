//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define WEAK 0
#define MODERATE 1
#define STRONG 2

int main() {
  char password[MIN_LENGTH + 1];
  int length, strength;

  printf("Enter your password: ");
  fgets(password, sizeof(password), stdin);
  password[strcspn(password, "\n")] = '\0';
  length = strlen(password);

  if (length < MIN_LENGTH) {
    printf("Oh the horror! Your password is too short!\n");
    return WEAK;
  }

  strength = STRONG;

  // Check for presence of lowercase letters
  for (int i = 0; i < length; i++) {
    if (isalpha(password[i]) && islower(password[i])) {
      continue;
    } else {
      strength--;
      break;
    }
  }

  if (strength <= MODERATE) {
    printf("Oh noes! Your password lacks lowercase letters!\n");
    return strength;
  }

  // Check for presence of uppercase letters
  for (int i = 0; i < length; i++) {
    if (isalpha(password[i]) && isupper(password[i])) {
      continue;
    } else {
      strength--;
      break;
    }
  }

  if (strength <= MODERATE) {
    printf("Oh dear! Your password lacks uppercase letters!\n");
    return strength;
  }

  // Check for presence of digits
  for (int i = 0; i < length; i++) {
    if (isdigit(password[i])) {
      continue;
    } else {
      strength--;
      break;
    }
  }

  if (strength <= MODERATE) {
    printf("Oh my! Your password lacks digits!\n");
    return strength;
  }

  // Check for presence of special characters
  for (int i = 0; i < length; i++) {
    if (!isalnum(password[i])) {
      continue;
      strength--;
      break;
    }
  }

  if (strength == MODERATE) {
    printf("Oh my goodness! Your password is just moderate.\n");
    return strength;
  }

  // Password is strong
  printf("Oh my word! Your password is strong!\n");
  return strength;
}