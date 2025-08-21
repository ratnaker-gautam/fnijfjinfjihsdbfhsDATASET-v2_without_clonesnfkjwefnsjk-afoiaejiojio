//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: creative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MESSAGE_LENGTH 50
#define MAX_KEY_LENGTH 20

// Function to encrypt a message using a Caesar Cipher
void encrypt_message(char *message, int key) {
  int i, j;
  char c, d;

  for (i = 0; i < strlen(message); i++) {
    c = message[i];
    if (c >= 'A' && c <= 'Z') {
      d = (c + key) % 26;
    } else if (c >= 'a' && c <= 'z') {
      d = (c + key) % 26;
    } else {
      d = c;
    }
    message[i] = d;
  }
}

// Function to decrypt a message using a Caesar Cipher
void decrypt_message(char *message, int key) {
  int i, j;
  char c, d;

  for (i = 0; i < strlen(message); i++) {
    c = message[i];
    if (c >= 'A' && c <= 'Z') {
      d = (c - key) % 26;
    } else if (c >= 'a' && c <= 'z') {
      d = (c - key) % 26;
    } else {
      d = c;
    }
    message[i] = d;
  }
}

int main() {
  char message[] = "Hello, World!";
  int key = 3; // Key for encryption

  // Encrypt the message
  encrypt_message(message, key);
  printf("Encrypted message: %s\n", message);

  // Decrypt the message
  decrypt_message(message, key);
  printf("Decrypted message: %s\n", message);

  return 0;
}