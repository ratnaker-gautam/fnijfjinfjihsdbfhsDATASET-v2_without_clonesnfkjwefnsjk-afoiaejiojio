//GEMINI-pro DATASET v1.0 Category: Secure Password Generator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 32
#define MAX_SPECIAL_CHARS 3

typedef struct {
  char *password;
  int length;
} Password;

Password generatePassword(int length, bool includeSymbols, bool includeNumbers, bool includeUppercase);
void freePassword(Password password);
bool isValidPassword(Password password);
void printPassword(Password password);

int main() {
  srand(time(NULL));

  Password password = generatePassword(10, true, true, true);
  if (isValidPassword(password)) {
    printPassword(password);
  } else {
    printf("Error: Invalid password generated.\n");
  }
  freePassword(password);

  return 0;
}

Password generatePassword(int length, bool includeSymbols, bool includeNumbers, bool includeUppercase) {
  if (length < MIN_LENGTH || length > MAX_LENGTH) {
    printf("Error: Invalid password length (%d).\n", length);
    exit(1);
  }

  char *password = malloc(sizeof(char) * (length + 1));
  if (password == NULL) {
    printf("Error: Could not allocate memory for password.\n");
    exit(1);
  }

  int index = 0;
  int numSymbols = 0;
  int numNumbers = 0;
  int numUppercase = 0;

  while (index < length) {
    int type = rand() % 3;
    char character;

    switch (type) {
      case 0:
        character = 'a' + (rand() % 26);
        break;
      case 1:
        character = '0' + (rand() % 10);
        break;
      case 2:
        character = '!' + (rand() % 15);
        break;
    }

    if (includeSymbols && type == 2 && numSymbols < MAX_SPECIAL_CHARS) {
      password[index++] = character;
      numSymbols++;
    } else if (includeNumbers && type == 1 && numNumbers < length / 3) {
      password[index++] = character;
      numNumbers++;
    } else if (includeUppercase && type == 0 && numUppercase < length / 3) {
      password[index++] = toupper(character);
      numUppercase++;
    } else {
      continue;
    }
  }
  password[index] = '\0';

  Password result = {password, length};
  return result;
}

void freePassword(Password password) {
  free(password.password);
}

bool isValidPassword(Password password) {
  if (password.length < MIN_LENGTH || password.length > MAX_LENGTH) {
    return false;
  }

  int numSymbols = 0;
  int numNumbers = 0;
  int numUppercase = 0;

  for (int i = 0; i < password.length; i++) {
    char character = password.password[i];

    if (islower(character)) {
      numSymbols++;
    } else if (isdigit(character)) {
      numNumbers++;
    } else if (isupper(character)) {
      numUppercase++;
    }
  }

  return numSymbols > 0 && numNumbers > 0 && numUppercase > 0;
}

void printPassword(Password password) {
  printf("Password: %s\n", password.password);
}