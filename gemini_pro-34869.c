//GEMINI-pro DATASET v1.0 Category: Encryption ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 16

unsigned char key[KEY_SIZE];
unsigned char plaintext[BLOCK_SIZE];
unsigned char ciphertext[BLOCK_SIZE];

void generate_key(void) {
  for (int i = 0; i < KEY_SIZE; i++) {
    key[i] = rand() % 256;
  }
}

void encrypt_block(unsigned char *plaintext, unsigned char *ciphertext) {
  for (int i = 0; i < BLOCK_SIZE; i++) {
    ciphertext[i] = plaintext[i] ^ key[i];
  }
}

void decrypt_block(unsigned char *ciphertext, unsigned char *plaintext) {
  for (int i = 0; i < BLOCK_SIZE; i++) {
    plaintext[i] = ciphertext[i] ^ key[i];
  }
}

int main(void) {
  generate_key();

  strcpy((char *)plaintext, "Hello, world!");

  printf("Plaintext: %s\n", plaintext);

  encrypt_block(plaintext, ciphertext);

  printf("Ciphertext: ");
  for (int i = 0; i < BLOCK_SIZE; i++) {
    printf("%02X", ciphertext[i]);
  }
  printf("\n");

  decrypt_block(ciphertext, plaintext);

  printf("Plaintext: %s\n", plaintext);

  return 0;
}