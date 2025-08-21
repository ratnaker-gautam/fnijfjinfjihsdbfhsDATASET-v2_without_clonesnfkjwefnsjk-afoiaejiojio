//GEMINI-pro DATASET v1.0 Category: Password Strength Checker ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The strength of a password is determined by the following factors:
// - Length: The longer the password, the harder it is to crack.
// - Character set: The more characters that are used in the password, the harder it is to crack.
// - Character distribution: The more evenly distributed the characters are in the password, the harder it is to crack.
// - Pattern avoidance: The more random the password, the harder it is to crack.

// This function calculates the strength of a password based on the factors described above.
int calculatePasswordStrength(char *password) {
  // Calculate the length of the password.
  int length = strlen(password);

  // Calculate the number of unique characters in the password.
  int uniqueCharacters = 0;
  for (int i = 0; i < length; i++) {
    int found = 0;
    for (int j = 0; j < i; j++) {
      if (password[i] == password[j]) {
        found = 1;
        break;
      }
    }
    if (!found) {
      uniqueCharacters++;
    }
  }

  // Calculate the character distribution of the password.
  int characterDistribution = 0;
  for (int i = 0; i < length; i++) {
    int count = 0;
    for (int j = 0; j < length; j++) {
      if (password[i] == password[j]) {
        count++;
      }
    }
    characterDistribution += abs(count - (length / uniqueCharacters));
  }

  // Calculate the pattern avoidance of the password.
  int patternAvoidance = 0;
  for (int i = 0; i < length - 2; i++) {
    if (password[i] == password[i + 1] && password[i + 1] == password[i + 2]) {
      patternAvoidance++;
    }
  }

  // Calculate the overall strength of the password.
  int strength = length * uniqueCharacters * characterDistribution * patternAvoidance;

  // Return the strength of the password.
  return strength;
}

// This function tests the password strength checker with a variety of passwords.
void testPasswordStrengthChecker() {
  // Create an array of passwords.
  char *passwords[] = {"password", "password123", "12345678", "qwertyuiop", "asdfghjkl"};

  // Calculate the strength of each password.
  for (int i = 0; i < 5; i++) {
    int strength = calculatePasswordStrength(passwords[i]);

    // Print the password and its strength.
    printf("%s: %d\n", passwords[i], strength);
  }
}

// This is the main function.
int main() {
  // Test the password strength checker.
  testPasswordStrengthChecker();

  return 0;
}