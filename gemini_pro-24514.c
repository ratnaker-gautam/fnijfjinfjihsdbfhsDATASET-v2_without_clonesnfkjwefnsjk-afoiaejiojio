//GEMINI-pro DATASET v1.0 Category: Password Strength Checker ; Style: expert-level
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

// Define the minimum and maximum password lengths.
#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 64

// Define the character classes used in the password strength calculation.
#define CHAR_CLASS_LOWERCASE 0
#define CHAR_CLASS_UPPERCASE 1
#define CHAR_CLASS_DIGIT 2
#define CHAR_CLASS_SPECIAL 3

// Define the weight factors for each character class.
#define CHAR_CLASS_WEIGHT_LOWERCASE 1
#define CHAR_CLASS_WEIGHT_UPPERCASE 2
#define CHAR_CLASS_WEIGHT_DIGIT 3
#define CHAR_CLASS_WEIGHT_SPECIAL 4

// Define the entropy calculation function.
double calculate_entropy(const char *password) {
  // Calculate the length of the password.
  int password_length = strlen(password);

  // Calculate the number of unique characters in the password.
  int unique_characters = 0;
  for (int i = 0; i < password_length; i++) {
    for (int j = i + 1; j < password_length; j++) {
      if (password[i] == password[j]) {
        unique_characters++;
        break;
      }
    }
  }

  // Calculate the number of character classes used in the password.
  int character_classes = 0;
  for (int i = 0; i < password_length; i++) {
    if (password[i] >= 'a' && password[i] <= 'z') {
      character_classes |= CHAR_CLASS_LOWERCASE;
    } else if (password[i] >= 'A' && password[i] <= 'Z') {
      character_classes |= CHAR_CLASS_UPPERCASE;
    } else if (password[i] >= '0' && password[i] <= '9') {
      character_classes |= CHAR_CLASS_DIGIT;
    } else {
      character_classes |= CHAR_CLASS_SPECIAL;
    }
  }

  // Calculate the entropy of the password.
  double entropy = 0;
  for (int i = 0; i < character_classes; i++) {
    int weight = 0;
    switch (i) {
      case CHAR_CLASS_LOWERCASE:
        weight = CHAR_CLASS_WEIGHT_LOWERCASE;
        break;
      case CHAR_CLASS_UPPERCASE:
        weight = CHAR_CLASS_WEIGHT_UPPERCASE;
        break;
      case CHAR_CLASS_DIGIT:
        weight = CHAR_CLASS_WEIGHT_DIGIT;
        break;
      case CHAR_CLASS_SPECIAL:
        weight = CHAR_CLASS_WEIGHT_SPECIAL;
        break;
    }
    entropy += weight * log2(unique_characters);
  }

  // Return the entropy of the password.
  return entropy;
}

// Define the password strength calculation function.
int calculate_password_strength(const char *password) {
  // Calculate the length of the password.
  int password_length = strlen(password);

  // Check if the password length is within the acceptable range.
  if (password_length < MIN_PASSWORD_LENGTH || password_length > MAX_PASSWORD_LENGTH) {
    return 0;
  }

  // Calculate the entropy of the password.
  double entropy = calculate_entropy(password);

  // Calculate the password strength based on the entropy.
  int password_strength = 0;
  if (entropy < 10) {
    password_strength = 1;
  } else if (entropy < 20) {
    password_strength = 2;
  } else if (entropy < 30) {
    password_strength = 3;
  } else {
    password_strength = 4;
  }

  // Return the password strength.
  return password_strength;
}

// Define the main function.
int main() {
  // Get the password from the user.
  char password[MAX_PASSWORD_LENGTH];
  printf("Enter a password: ");
  fgets(password, sizeof(password), stdin);

  // Calculate the password strength.
  int password_strength = calculate_password_strength(password);

  // Print the password strength.
  printf("Password strength: %d\n", password_strength);

  // Return 0 to indicate success.
  return 0;
}