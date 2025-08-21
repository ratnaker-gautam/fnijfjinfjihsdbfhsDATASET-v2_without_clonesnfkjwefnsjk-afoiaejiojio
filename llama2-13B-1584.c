//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PASSWORD_LENGTH 20
#define CHAR_SET "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"

// Function to generate a random password
void generate_password(char *password) {
  int i, j, k;
  for (i = 0; i < PASSWORD_LENGTH; i++) {
    // Generate a random index in the character set
    j = rand() % strlen(CHAR_SET);
    // Generate a random character from the set
    k = CHAR_SET[j];
    // Add the character to the password
    password[i] = k;
  }
}

// Function to check the strength of a password
int check_password_strength(char *password) {
  int i, j;
  int strength = 0;
  for (i = 0; i < PASSWORD_LENGTH; i++) {
    // Check if the character is a letter or digit
    if (isalpha(password[i]) || isdigit(password[i])) {
      // Increment the strength if the character is a letter or digit
      strength++;
    }
    // Check if the character is repeated
    else if (i < PASSWORD_LENGTH - 1 && password[i] == password[i + 1]) {
      // Decrement the strength if the character is repeated
      strength--;
    }
  }
  return strength;
}

int main() {
  // Generate a random password
  char password[PASSWORD_LENGTH];
  generate_password(password);
  printf("Generated password: %s\n", password);

  // Check the strength of the password
  int strength = check_password_strength(password);
  printf("Password strength: %d\n", strength);

  return 0;
}