//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define KEY 0x12345678
#define BLOCK_SIZE 16

void encrypt(char *message, char *key) {
  int i, j, k;
  char temp[BLOCK_SIZE];

  for (i = 0; i < strlen(message); i += BLOCK_SIZE) {
    j = strcspn(message + i, "\0");
    if (j > BLOCK_SIZE) {
      j = BLOCK_SIZE;
    }
    for (k = 0; k < j; k++) {
      temp[k] = message[i + k] ^ key[k];
    }
    memcpy(message + i, temp, j);
  }
}

void decrypt(char *message, char *key) {
  int i, j, k;
  char temp[BLOCK_SIZE];

  for (i = 0; i < strlen(message); i += BLOCK_SIZE) {
    j = strcspn(message + i, "\0");
    if (j > BLOCK_SIZE) {
      j = BLOCK_SIZE;
    }
    for (k = 0; k < j; k++) {
      temp[k] = message[i + k] ^ key[k];
    }
    memcpy(message + i, temp, j);
  }
}

int main() {
  char message[] = "Hello, World!";
  char key[] = "0123456789abcdef";

  encrypt(message, key);
  printf("Encrypted message: %s\n", message);

  decrypt(message, key);
  printf("Decrypted message: %s\n", message);

  return 0;
}