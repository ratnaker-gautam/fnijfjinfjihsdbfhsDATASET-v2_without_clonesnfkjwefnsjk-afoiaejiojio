//GEMINI-pro DATASET v1.0 Category: Encryption ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 16

unsigned char key[KEY_SIZE] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
                                0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};

void encrypt(unsigned char *plaintext, unsigned char *ciphertext) {
  unsigned char state[BLOCK_SIZE];
  memcpy(state, plaintext, BLOCK_SIZE);

  // AddRoundKey
  for (int i = 0; i < BLOCK_SIZE; i++) {
    state[i] ^= key[i];
  }

  // ShiftRows
  unsigned char tmp;
  tmp = state[1];
  state[1] = state[5];
  state[5] = state[9];
  state[9] = state[13];
  state[13] = state[2];
  state[2] = state[6];
  state[6] = state[10];
  state[10] = state[14];
  state[14] = tmp;

  // MixColumns
  unsigned char a, b, c, d;
  for (int i = 0; i < BLOCK_SIZE; i += 4) {
    a = state[i];
    b = state[i + 1];
    c = state[i + 2];
    d = state[i + 3];

    state[i] = a ^ ((b << 1) ^ (b >> 7)) ^ ((c << 2) ^ (c >> 6)) ^ ((d << 3) ^ (d >> 5));
    state[i + 1] = b ^ ((c << 1) ^ (c >> 7)) ^ ((d << 2) ^ (d >> 6)) ^ ((a << 3) ^ (a >> 5));
    state[i + 2] = c ^ ((d << 1) ^ (d >> 7)) ^ ((a << 2) ^ (a >> 6)) ^ ((b << 3) ^ (b >> 5));
    state[i + 3] = d ^ ((a << 1) ^ (a >> 7)) ^ ((b << 2) ^ (b >> 6)) ^ ((c << 3) ^ (c >> 5));
  }

  // AddRoundKey
  for (int i = 0; i < BLOCK_SIZE; i++) {
    ciphertext[i] = state[i] ^ key[i];
  }
}

int main() {
  unsigned char plaintext[BLOCK_SIZE] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
                                        0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
  unsigned char ciphertext[BLOCK_SIZE];

  encrypt(plaintext, ciphertext);

  for (int i = 0; i < BLOCK_SIZE; i++) {
    printf("%02X ", ciphertext[i]);
  }
  printf("\n");

  return 0;
}