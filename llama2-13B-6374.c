//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define MESSAGE_SIZE 256

// Define the encryption and decryption functions
void encrypt(char *message, char *key);
void decrypt(char *ciphertext, char *key);

int main() {
  // Generate a random key
  char key[KEY_SIZE];
  for (int i = 0; i < KEY_SIZE; i++) {
    key[i] = rand() % 256;
  }

  // Generate a random message
  char message[MESSAGE_SIZE];
  for (int i = 0; i < MESSAGE_SIZE; i++) {
    message[i] = rand() % 256;
  }

  // Encrypt the message
  encrypt(message, key);

  // Print the encrypted message
  printf("Encrypted message: ");
  for (int i = 0; i < MESSAGE_SIZE; i++) {
    printf("%02x", message[i]);
  }
  printf("\n");

  // Decrypt the message
  decrypt(message, key);

  // Print the decrypted message
  printf("Decrypted message: ");
  for (int i = 0; i < MESSAGE_SIZE; i++) {
    printf("%c", message[i]);
  }
  printf("\n");

  return 0;
}

// Define the encryption function
void encrypt(char *message, char *key) {
  // Initialize the ciphertext array
  char ciphertext[MESSAGE_SIZE];

  // Loop through each character of the message
  for (int i = 0; i < MESSAGE_SIZE; i++) {
    // Calculate the XOR of the message character and the key character
    char xor = message[i] ^ key[i % KEY_SIZE];

    // Encrypt the character by shifting the XOR by the key position
    ciphertext[i] = xor >> (i % KEY_SIZE);
  }

  // Print the encrypted message
  printf("Encrypted message: ");
  for (int i = 0; i < MESSAGE_SIZE; i++) {
    printf("%02x", ciphertext[i]);
  }
  printf("\n");
}

// Define the decryption function
void decrypt(char *ciphertext, char *key) {
  // Initialize the message array
  char message[MESSAGE_SIZE];

  // Loop through each character of the ciphertext
  for (int i = 0; i < MESSAGE_SIZE; i++) {
    // Calculate the XOR of the ciphertext character and the key character
    char xor = ciphertext[i] ^ key[i % KEY_SIZE];

    // Decrypt the character by shifting the XOR by the key position
    message[i] = xor << (i % KEY_SIZE);
  }

  // Print the decrypted message
  printf("Decrypted message: ");
  for (int i = 0; i < MESSAGE_SIZE; i++) {
    printf("%c", message[i]);
  }
  printf("\n");
}