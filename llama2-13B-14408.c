//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: lively
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MESSAGE_LENGTH 50
#define MAX_KEY_LENGTH 20

// Define a function to generate a random key
void generate_key(char *key) {
  int i;
  for (i = 0; i < MAX_KEY_LENGTH; i++) {
    key[i] = 'a' + (rand() % 26);
  }
}

// Define a function to encrypt the message
void encrypt(char *message, char *key) {
  int i, j, k;
  char c, d, e;

  // Step 1: Shift the message by a certain number of positions
  for (i = 0; i < strlen(message); i++) {
    c = message[i];
    if (c >= 'a' && c <= 'z') {
      c = c + (rand() % 26);
    }
    message[i] = c;
  }

  // Step 2: XOR the message with the key
  for (i = 0; i < strlen(message); i++) {
    c = message[i];
    for (j = 0; j < strlen(key); j++) {
      d = key[j];
      e = c ^ d;
      message[i] = e;
      c = e;
    }
  }
}

// Define a function to decrypt the message
void decrypt(char *message, char *key) {
  int i, j, k;
  char c, d, e;

  // Step 1: Shift the message by a certain number of positions
  for (i = 0; i < strlen(message); i++) {
    c = message[i];
    if (c >= 'a' && c <= 'z') {
      c = c - (rand() % 26);
    }
    message[i] = c;
  }

  // Step 2: XOR the message with the key
  for (i = 0; i < strlen(message); i++) {
    c = message[i];
    for (j = 0; j < strlen(key); j++) {
      d = key[j];
      e = c ^ d;
      message[i] = e;
      c = e;
    }
  }
}

int main() {
  char message[MAX_MESSAGE_LENGTH];
  char key[MAX_KEY_LENGTH];

  // Ask the user for the message and key
  printf("Enter your message: ");
  fgets(message, MAX_MESSAGE_LENGTH, stdin);
  printf("Enter your key: ");
  fgets(key, MAX_KEY_LENGTH, stdin);

  // Encrypt the message
  encrypt(message, key);

  // Print the encrypted message
  printf("Encrypted message: ");
  for (int i = 0; i < strlen(message); i++) {
    printf("%c", message[i]);
  }

  // Decrypt the message
  decrypt(message, key);

  // Print the decrypted message
  printf("Decrypted message: ");
  for (int i = 0; i < strlen(message); i++) {
    printf("%c", message[i]);
  }

  return 0;
}