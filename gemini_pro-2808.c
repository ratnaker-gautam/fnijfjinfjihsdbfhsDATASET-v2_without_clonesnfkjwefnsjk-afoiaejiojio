//GEMINI-pro DATASET v1.0 Category: Encryption ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SHOCKING_BLOCK_SIZE 16

static void encrypt(unsigned char *plaintext, unsigned char *key, unsigned char *ciphertext) {
  unsigned char buffer[SHOCKING_BLOCK_SIZE];
  unsigned int i;

  for (i = 0; i < SHOCKING_BLOCK_SIZE; i++) {
    buffer[i] = plaintext[i] ^ key[i];
  }

  for (i = 0; i < SHOCKING_BLOCK_SIZE; i++) {
    ciphertext[i] = buffer[i];
  }
}

static void decrypt(unsigned char *ciphertext, unsigned char *key, unsigned char *plaintext) {
  unsigned char buffer[SHOCKING_BLOCK_SIZE];
  unsigned int i;

  for (i = 0; i < SHOCKING_BLOCK_SIZE; i++) {
    buffer[i] = ciphertext[i] ^ key[i];
  }

  for (i = 0; i < SHOCKING_BLOCK_SIZE; i++) {
    plaintext[i] = buffer[i];
  }
}

int main() {
  unsigned char key[] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};
  unsigned char plaintext[] = "This is a secret message.";
  unsigned char ciphertext[SHOCKING_BLOCK_SIZE];
  unsigned int i;

  printf("Plaintext: %s\n", plaintext);

  encrypt(plaintext, key, ciphertext);

  printf("Ciphertext: ");
  for (i = 0; i < SHOCKING_BLOCK_SIZE; i++) {
    printf("%02X", ciphertext[i]);
  }
  printf("\n");

  decrypt(ciphertext, key, plaintext);

  printf("Plaintext: %s\n", plaintext);

  return 0;
}