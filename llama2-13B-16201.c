//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 16

// Function to generate a random key
void generate_key(unsigned char *key) {
  srand(time(NULL));
  for (int i = 0; i < KEY_SIZE; i++) {
    key[i] = (unsigned char)rand() % 256;
  }
}

// Function to encrypt a message
void encrypt(unsigned char *message, unsigned char *key) {
  for (int i = 0; i < strlen(message); i++) {
    // XOR the message with the key
    message[i] = message[i] ^ key[i % KEY_SIZE];
  }
}

// Function to decrypt a message
void decrypt(unsigned char *message, unsigned char *key) {
  for (int i = 0; i < strlen(message); i++) {
    // XOR the message with the key (in reverse)
    message[i] = message[i] ^ (key[i % KEY_SIZE] + message[i] % 256);
  }
}

int main() {
  // Generate a random key
  unsigned char key[KEY_SIZE];
  generate_key(key);

  // Prompt the user for a message
  printf("Enter a message: ");
  char message[1024];
  fgets(message, 1024, stdin);

  // Encrypt the message
  encrypt(message, key);

  // Print the encrypted message
  printf("Encrypted message: ");
  for (int i = 0; i < strlen(message); i++) {
    printf("%02x", message[i]);
  }
  printf("\n");

  // Decrypt the message
  decrypt(message, key);

  // Print the decrypted message
  printf("Decrypted message: ");
  for (int i = 0; i < strlen(message); i++) {
    printf("%c", message[i]);
  }
  printf("\n");

  return 0;
}