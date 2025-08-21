//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MESSAGE_LENGTH 1024
#define MAX_KEY_LENGTH 32

void encrypt(char *message, char *key);
void decrypt(char *encrypted_message, char *key);

int main() {
  char message[MAX_MESSAGE_LENGTH];
  char key[MAX_KEY_LENGTH];
  char encrypted_message[MAX_MESSAGE_LENGTH];

  printf("Welcome to the Grateful Encryption Program! \n");

  printf("Please enter a message: ");
  fgets(message, MAX_MESSAGE_LENGTH, stdin);

  printf("Please enter a key: ");
  fgets(key, MAX_KEY_LENGTH, stdin);

  encrypt(message, key);

  printf("Encrypted message: ");
  printf("%s\n", encrypted_message);

  decrypt(encrypted_message, key);

  printf("Decrypted message: ");
  printf("%s\n", message);

  return 0;
}

void encrypt(char *message, char *key) {
  int i, j;
  char temp;

  for (i = 0; i < strlen(message); i++) {
    temp = message[i];
    for (j = 0; j < strlen(key); j++) {
      if (temp ^= key[j]) {
        break;
      }
    }
  }
}

void decrypt(char *encrypted_message, char *key) {
  int i, j;
  char temp;

  for (i = 0; i < strlen(encrypted_message); i++) {
    temp = encrypted_message[i];
    for (j = 0; j < strlen(key); j++) {
      if (temp ^= key[j]) {
        break;
      }
    }
  }
}