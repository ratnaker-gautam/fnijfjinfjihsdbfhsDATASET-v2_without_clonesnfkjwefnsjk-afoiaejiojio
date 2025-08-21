//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_LENGTH 16
#define MESSAGE_LENGTH 256

// Function to encrypt a message using the Caesar Cipher
void encrypt_message(char *message, int key) {
  int i, j;
  char encrypted_message[MESSAGE_LENGTH];

  for (i = 0; i < MESSAGE_LENGTH; i++) {
    encrypted_message[i] = message[i] + (key % 26);

    // If the encrypted character is greater than 'z' or less than 'a',
    // wrap around to the beginning of the alphabet
    if (encrypted_message[i] > 'z') {
      encrypted_message[i] = encrypted_message[i] - 26;
    } else if (encrypted_message[i] < 'a') {
      encrypted_message[i] = encrypted_message[i] + 26;
    }
  }

  return encrypted_message;
}

// Function to decrypt an encrypted message using the Caesar Cipher
void decrypt_message(char *encrypted_message, int key) {
  int i, j;
  char message[MESSAGE_LENGTH];

  for (i = 0; i < MESSAGE_LENGTH; i++) {
    message[i] = encrypted_message[i] - (key % 26);

    // If the decrypted character is less than 'a', wrap around to the end of the alphabet
    if (message[i] < 'a') {
      message[i] = message[i] + 26;
    }
  }

  return message;
}

int main() {
  char message[] = "Hello, World!";
  int key = 3; // Key for encryption
  char encrypted_message[MESSAGE_LENGTH];

  // Encrypt the message
  encrypt_message(message, key);
  printf("Encrypted message: %s\n", encrypted_message);

  // Decrypt the message
  decrypt_message(encrypted_message, key);
  printf("Decrypted message: %s\n", message);

  return 0;
}