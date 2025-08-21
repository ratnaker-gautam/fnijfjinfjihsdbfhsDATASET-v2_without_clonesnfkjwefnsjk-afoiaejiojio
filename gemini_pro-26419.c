//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 256

// Function to generate a random key
void generate_key(unsigned char *key, int key_size) {
  int i;
  for (i = 0; i < key_size; i++) {
    key[i] = rand() % 256;
  }
}

// Function to encrypt a message using a key
void encrypt_message(unsigned char *message, int message_size, unsigned char *key, int key_size) {
  int i;
  for (i = 0; i < message_size; i++) {
    message[i] ^= key[i % key_size];
  }
}

// Function to decrypt a message using a key
void decrypt_message(unsigned char *message, int message_size, unsigned char *key, int key_size) {
  int i;
  for (i = 0; i < message_size; i++) {
    message[i] ^= key[i % key_size];
  }
}

// Function to test the encryption and decryption functions
int test_cryptography() {
  int key_size = 16;  // 128-bit key
  unsigned char key[MAX_KEY_SIZE];
  unsigned char message[] = "This is a secret message.";
  int message_size = strlen(message);

  generate_key(key, key_size);
  printf("Key: ");
  for (int i = 0; i < key_size; i++) {
    printf("%02x", key[i]);
  }
  printf("\n\n");

  printf("Original message: %s\n\n", message);

  encrypt_message(message, message_size, key, key_size);
  printf("Encrypted message: ");
  for (int i = 0; i < message_size; i++) {
    printf("%02x", message[i]);
  }
  printf("\n\n");

  decrypt_message(message, message_size, key, key_size);
  printf("Decrypted message: %s\n", message);

  return 0;
}

int main() {
  test_cryptography();

  return 0;
}