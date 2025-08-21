//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MESSAGE_LENGTH 100
#define MAX_KEY_LENGTH 20

// Define a function to generate a random key
void generate_key(char *key) {
  srand(time(NULL));
  for (int i = 0; i < MAX_KEY_LENGTH; i++) {
    key[i] = 'A' + (rand() % 26);
  }
}

// Define a function to encrypt the message
void encrypt(char *message, char *key) {
  int i, j;
  for (i = 0; i < strlen(message); i++) {
    for (j = 0; j < strlen(key); j++) {
      if (message[i] == key[j]) {
        message[i] = message[i] + (key[j] - 'A');
      }
    }
  }
}

// Define a function to decrypt the message
void decrypt(char *message, char *key) {
  int i, j;
  for (i = 0; i < strlen(message); i++) {
    for (j = 0; j < strlen(key); j++) {
      if (message[i] == message[i] - (key[j] - 'A'), j) {
        message[i] = key[j];
      }
    }
  }
}

int main() {
  char message[MAX_MESSAGE_LENGTH];
  char key[MAX_KEY_LENGTH];
  printf("Enter a message: ");
  fgets(message, MAX_MESSAGE_LENGTH, stdin);
  printf("Enter a key: ");
  fgets(key, MAX_KEY_LENGTH, stdin);

  // Generate a random key
  generate_key(key);

  // Encrypt the message
  encrypt(message, key);

  // Print the encrypted message
  printf("Encrypted message: %s\n", message);

  // Decrypt the message
  decrypt(message, key);

  // Print the decrypted message
  printf("Decrypted message: %s\n", message);

  return 0;
}