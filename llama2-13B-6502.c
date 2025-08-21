//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define MAX_MESSAGE_LENGTH 1024

// Function to generate a random key
void generate_key(char *key) {
  int i, j;
  for (i = 0; i < KEY_SIZE; i++) {
    key[i] = (char)rand() % 26 + 'A';
  }
}

// Function to encrypt a message
void encrypt_message(char *message, char *key) {
  int i, j, k;
  for (i = 0; i < strlen(message); i++) {
    j = (int)message[i] - 'A';
    k = (j + (int)key[i % strlen(key)]) % 26;
    message[i] = (char)k + 'A';
  }
}

// Function to decrypt a message
void decrypt_message(char *message, char *key) {
  int i, j, k;
  for (i = 0; i < strlen(message); i++) {
    j = (int)message[i] - 'A';
    k = (j - (int)key[i % strlen(key)]) % 26;
    message[i] = (char)k + 'A';
  }
}

int main() {
  char message[] = "Hello, World!";
  char key[] = "This is a secret key";

  // Generate a random key
  generate_key(key);

  // Encrypt the message
  encrypt_message(message, key);

  // Print the encrypted message
  printf("Encrypted message: %s\n", message);

  // Decrypt the message
  decrypt_message(message, key);

  // Print the decrypted message
  printf("Decrypted message: %s\n", message);

  return 0;
}