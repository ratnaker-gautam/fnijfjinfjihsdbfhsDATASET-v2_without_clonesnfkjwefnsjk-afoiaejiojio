//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORDS 10
#define MAX_LENGTH 20

// Global variables
char *passwords[MAX_PASSWORDS];
int passwordCount = 0;

// Function to generate a random password
void generatePassword() {
  int length = rand() % MAX_LENGTH + 1;
  char password[length];
  for (int i = 0; i < length; i++) {
    password[i] = 'a' + (rand() % 26);
  }
  passwords[passwordCount] = password;
  passwordCount++;
}

// Function to check if a password exists
int checkPassword(char *password) {
  for (int i = 0; i < passwordCount; i++) {
    if (strcmp(passwords[i], password) == 0) {
      return 1;
    }
  }
  return 0;
}

// Function to add a new password
void addPassword(char *password) {
  for (int i = 0; i < passwordCount; i++) {
    if (strcmp(passwords[i], password) != 0) {
      passwords[i] = password;
      return;
    }
  }
  passwordCount++;
  passwords[passwordCount] = password;
}

// Function to retrieve a password
char *getPassword(int index) {
  return passwords[index];
}

int main() {
  srand(time(NULL)); // For randomness

  // Initialize the password array with some default passwords
  for (int i = 0; i < MAX_PASSWORDS; i++) {
    passwords[i] = "Pwazzard";
  }

  // Add some new passwords
  addPassword("FuzzyWuzzy");
  addPassword("PurplePizzazz");
  addPassword("TigerTail");

  // Check if a password exists
  if (checkPassword("FuzzyWuzzy")) {
    printf("FuzzyWuzzy is a valid password!\n");
  } else {
    printf("FuzzyWuzzy is not a valid password :(");
  }

  // Retrieve a password
  char *password = getPassword(1);
  printf("Here's the first password: %s\n", password);

  // Generate a new password
  generatePassword();

  return 0;
}