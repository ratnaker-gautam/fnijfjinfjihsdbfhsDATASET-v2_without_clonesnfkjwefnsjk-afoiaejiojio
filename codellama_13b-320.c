//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: cheerful
/*
* Password Strength Checker - Cheerful Style
*
* This program checks the strength of a given password
* and provides feedback on its strength.
*/

#include <stdio.h>
#include <string.h>

// Function to check the strength of a password
int checkPasswordStrength(char* password) {
  // Check if the password is empty
  if (strlen(password) == 0) {
    printf("Password cannot be empty!\n");
    return 0;
  }

  // Check if the password contains a digit
  int containsDigit = 0;
  for (int i = 0; i < strlen(password); i++) {
    if (password[i] >= '0' && password[i] <= '9') {
      containsDigit = 1;
      break;
    }
  }
  if (!containsDigit) {
    printf("Password must contain at least one digit!\n");
    return 0;
  }

  // Check if the password contains a special character
  int containsSpecial = 0;
  for (int i = 0; i < strlen(password); i++) {
    if (password[i] >= '!' && password[i] <= '/') {
      containsSpecial = 1;
      break;
    }
  }
  if (!containsSpecial) {
    printf("Password must contain at least one special character!\n");
    return 0;
  }

  // Check if the password contains a lowercase letter
  int containsLower = 0;
  for (int i = 0; i < strlen(password); i++) {
    if (password[i] >= 'a' && password[i] <= 'z') {
      containsLower = 1;
      break;
    }
  }
  if (!containsLower) {
    printf("Password must contain at least one lowercase letter!\n");
    return 0;
  }

  // Check if the password contains an uppercase letter
  int containsUpper = 0;
  for (int i = 0; i < strlen(password); i++) {
    if (password[i] >= 'A' && password[i] <= 'Z') {
      containsUpper = 1;
      break;
    }
  }
  if (!containsUpper) {
    printf("Password must contain at least one uppercase letter!\n");
    return 0;
  }

  // Check if the password is longer than 8 characters
  if (strlen(password) < 8) {
    printf("Password must be at least 8 characters long!\n");
    return 0;
  }

  // Password is valid
  printf("Password is strong!\n");
  return 1;
}

int main() {
  // Get user input for password
  char password[100];
  printf("Enter password: ");
  scanf("%s", password);

  // Check the strength of the password
  int valid = checkPasswordStrength(password);

  // Print the result
  if (valid) {
    printf("Password is strong!\n");
  } else {
    printf("Password is weak!\n");
  }

  return 0;
}