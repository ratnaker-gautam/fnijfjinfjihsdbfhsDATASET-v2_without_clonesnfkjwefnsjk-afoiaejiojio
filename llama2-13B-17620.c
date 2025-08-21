//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_KEY_SIZE 16
#define MAX_MESSAGE_SIZE 1024

// Generate a random key
void generate_key(char *key) {
  int i, j;
  for (i = 0; i < MAX_KEY_SIZE; i++) {
    key[i] = 'a' + (rand() % 26);
  }
}

// Encrypt the message
void encrypt(char *message, char *key) {
  int i, j;
  for (i = 0; i < strlen(message); i++) {
    j = message[i] - 'a';
    if (j >= 0 && j <= 25) {
      message[i] = (j + key[j % strlen(key)]) % 26 + 'a';
    } else {
      message[i] = 'z' - (j - 26) % 26 + 'a';
    }
  }
}

// Decrypt the message
void decrypt(char *message, char *key) {
  int i, j;
  for (i = 0; i < strlen(message); i++) {
    j = message[i] - 'a';
    if (j >= 0 && j <= 25) {
      message[i] = (j - key[j % strlen(key)]) % 26 + 'a';
    } else {
      message[i] = 'z' - (j - 26) % 26 + 'a';
    }
  }
}

int main() {
  char key[MAX_KEY_SIZE];
  generate_key(key);
  char message[MAX_MESSAGE_SIZE];
  gets(message);
  encrypt(message, key);
  printf("Encrypted message: %s\n", message);
  decrypt(message, key);
  printf("Decrypted message: %s\n", message);
  return 0;
}