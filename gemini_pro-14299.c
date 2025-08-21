//GEMINI-pro DATASET v1.0 Category: Modern Encryption ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_LENGTH 16

// Generate a random key.
void generate_key(unsigned char *key) {
  int i;
  for (i = 0; i < KEY_LENGTH; i++) {
    key[i] = rand() % 256;
  }
}

// Encrypt a message using the given key.
void encrypt(unsigned char *message, unsigned char *key) {
  int i;
  for (i = 0; i < strlen(message); i++) {
    message[i] ^= key[i % KEY_LENGTH];
  }
}

// Decrypt a message using the given key.
void decrypt(unsigned char *message, unsigned char *key) {
  int i;
  for (i = 0; i < strlen(message); i++) {
    message[i] ^= key[i % KEY_LENGTH];
  }
}

int main() {
  // Generate a random key.
  unsigned char key[KEY_LENGTH];
  generate_key(key);

  // Get the message from the user.
  char message[1024];
  printf("Enter the message to be encrypted: ");
  fgets(message, 1024, stdin);

  // Encrypt the message.
  encrypt(message, key);

  // Print the encrypted message.
  printf("Encrypted message: %s", message);

  // Decrypt the message.
  decrypt(message, key);

  // Print the decrypted message.
  printf("Decrypted message: %s", message);

  return 0;
}