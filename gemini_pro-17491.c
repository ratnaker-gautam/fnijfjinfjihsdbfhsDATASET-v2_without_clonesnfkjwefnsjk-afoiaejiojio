//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of bytes to encrypt
#define NUM_BYTES 1024

// Define the encryption key
#define KEY 123

// Define the encryption function
void encrypt(unsigned char *data, unsigned int size) {
  for (unsigned int i = 0; i < size; i++) {
    data[i] ^= KEY;
  }
}

// Define the decryption function
void decrypt(unsigned char *data, unsigned int size) {
  for (unsigned int i = 0; i < size; i++) {
    data[i] ^= KEY;
  }
}

// Define the main function
int main(void) {
  // Seed the random number generator
  srand(time(NULL));

  // Generate random data
  unsigned char data[NUM_BYTES];
  for (unsigned int i = 0; i < NUM_BYTES; i++) {
    data[i] = rand() % 256;
  }

  // Print the original data
  printf("Original data:\n");
  for (unsigned int i = 0; i < NUM_BYTES; i++) {
    printf("%02x ", data[i]);
  }
  printf("\n");

  // Encrypt the data
  encrypt(data, NUM_BYTES);

  // Print the encrypted data
  printf("Encrypted data:\n");
  for (unsigned int i = 0; i < NUM_BYTES; i++) {
    printf("%02x ", data[i]);
  }
  printf("\n");

  // Decrypt the data
  decrypt(data, NUM_BYTES);

  // Print the decrypted data
  printf("Decrypted data:\n");
  for (unsigned int i = 0; i < NUM_BYTES; i++) {
    printf("%02x ", data[i]);
  }
  printf("\n");

  return 0;
}