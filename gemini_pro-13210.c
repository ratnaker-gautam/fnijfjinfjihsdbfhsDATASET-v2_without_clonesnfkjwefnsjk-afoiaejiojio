//GEMINI-pro DATASET v1.0 Category: Secure Password Generator ; Style: future-proof
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 16

int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Define the character sets for the password.
  char lowercase_characters[] = "abcdefghijklmnopqrstuvwxyz";
  char uppercase_characters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
  char numeric_characters[] = "0123456789";
  char special_characters[] = "!@#$%^&*()-_=+";

  // Create the password string.
  char password[PASSWORD_LENGTH + 1] = ""; // +1 for the null terminator

  // Generate the password.
  for (int i = 0; i < PASSWORD_LENGTH; i++) {
    // Select a random character set.
    int character_set_index = rand() % 4;

    // Select a random character from the selected character set.
    switch (character_set_index) {
      case 0:
        password[i] = lowercase_characters[rand() % strlen(lowercase_characters)];
        break;
      case 1:
        password[i] = uppercase_characters[rand() % strlen(uppercase_characters)];
        break;
      case 2:
        password[i] = numeric_characters[rand() % strlen(numeric_characters)];
        break;
      case 3:
        password[i] = special_characters[rand() % strlen(special_characters)];
        break;
    }
  }

  // Null-terminate the password string.
  password[PASSWORD_LENGTH] = '\0';

  // Print the password.
  printf("Password: %s\n", password);

  return 0;
}