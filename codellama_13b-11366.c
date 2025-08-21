//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: multivariable
// Password Strength Checker Example Program
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

// Define constants for password strength
#define MIN_LENGTH 8
#define MAX_LENGTH 16
#define MIN_UPPER 1
#define MIN_LOWER 1
#define MIN_DIGIT 1
#define MIN_SPECIAL 1

// Define function to check password strength
bool check_password_strength(const char *password) {
  int len = strlen(password);
  int upper = 0, lower = 0, digit = 0, special = 0;

  // Check password length
  if (len < MIN_LENGTH || len > MAX_LENGTH) {
    return false;
  }

  // Check for at least one uppercase, lowercase, digit, and special character
  for (int i = 0; i < len; i++) {
    if (isupper(password[i])) {
      upper++;
    } else if (islower(password[i])) {
      lower++;
    } else if (isdigit(password[i])) {
      digit++;
    } else if (ispunct(password[i])) {
      special++;
    }
  }

  if (upper < MIN_UPPER || lower < MIN_LOWER || digit < MIN_DIGIT || special < MIN_SPECIAL) {
    return false;
  }

  return true;
}

int main() {
  char password[16];

  // Get password from user
  printf("Enter password: ");
  fgets(password, sizeof(password), stdin);

  // Check password strength
  bool is_strong = check_password_strength(password);

  // Display password strength
  if (is_strong) {
    printf("Strong password\n");
  } else {
    printf("Weak password\n");
  }

  return 0;
}