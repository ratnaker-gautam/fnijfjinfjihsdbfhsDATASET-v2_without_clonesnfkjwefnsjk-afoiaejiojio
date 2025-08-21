//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MESSAGE_LENGTH 1024
#define MAX_KEY_LENGTH 32

// Function to encrypt a message using a Caesar cipher
void encrypt_message(char *message, int key) {
  int i, j;
  char c;

  // Shift each letter in the message by the given key
  for (i = 0; i < strlen(message); i++) {
    c = message[i];
    if (c >= 'a' && c <= 'z') {
      c = (c + key) % 26;
    } else if (c >= 'A' && c <= 'Z') {
      c = (c + key) % 26;
    } else {
      c = c + key;
    }
    message[i] = c;
  }
}

// Function to decrypt a message using a Caesar cipher
void decrypt_message(char *message, int key) {
  int i, j;
  char c;

  // Shift each letter in the message by the given key in reverse
  for (i = strlen(message) - 1; i >= 0; i--) {
    c = message[i];
    if (c >= 'a' && c <= 'z') {
      c = (c - key) % 26;
    } else if (c >= 'A' && c <= 'Z') {
      c = (c - key) % 26;
    } else {
      c = c - key;
    }
    message[i] = c;
  }
}

int main() {
  char message[] = "THE QUICK BROWN FOX JUMPS OVER THE LAZY DOG";
  int key = 3; // Key for encryption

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