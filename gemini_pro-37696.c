//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 32
#define BLOCK_SIZE 16

void encrypt(unsigned char *plaintext, unsigned char *key, unsigned char *ciphertext) {
  unsigned int i, j, k;
  unsigned char temp[BLOCK_SIZE];

  for (i = 0; i < BLOCK_SIZE; i++) {
    temp[i] = plaintext[i];
  }

  for (i = 0; i < 10; i++) {
    for (j = 0; j < BLOCK_SIZE; j++) {
      ciphertext[j] = temp[j] ^ key[j];
    }

    for (j = 0; j < BLOCK_SIZE - 1; j++) {
      temp[j] = temp[j + 1];
    }

    temp[BLOCK_SIZE - 1] = ciphertext[0];
  }
}

void decrypt(unsigned char *ciphertext, unsigned char *key, unsigned char *plaintext) {
  unsigned int i, j, k;
  unsigned char temp[BLOCK_SIZE];

  for (i = 0; i < BLOCK_SIZE; i++) {
    temp[i] = ciphertext[i];
  }

  for (i = 0; i < 10; i++) {
    for (j = 0; j < BLOCK_SIZE - 1; j++) {
      temp[j + 1] = temp[j];
    }

    temp[0] = ciphertext[BLOCK_SIZE - 1];

    for (j = 0; j < BLOCK_SIZE; j++) {
      plaintext[j] = temp[j] ^ key[j];
    }
  }
}

int main() {
  unsigned char plaintext[BLOCK_SIZE] = "Hello, world!";
  unsigned char key[KEY_SIZE] = "This is a secret key";
  unsigned char ciphertext[BLOCK_SIZE];

  // Encrypt the plaintext
  encrypt(plaintext, key, ciphertext);

  // Decrypt the ciphertext
  decrypt(ciphertext, key, plaintext);

  // Print the decrypted plaintext
  printf("Decrypted plaintext: %s\n", plaintext);

  return 0;
}