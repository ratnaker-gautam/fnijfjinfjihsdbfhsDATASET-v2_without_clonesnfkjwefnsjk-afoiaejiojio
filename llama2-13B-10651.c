//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define MESSAGE_SIZE 256

// Global variables
char message[MESSAGE_SIZE];
char key[KEY_SIZE];

// Function to generate a random key
void generate_key() {
  int i;
  for (i = 0; i < KEY_SIZE; i++) {
    key[i] = rand() % 256;
  }
}

// Function to encrypt the message
void encrypt_message() {
  int i, j;
  for (i = 0; i < MESSAGE_SIZE; i++) {
    for (j = 0; j < KEY_SIZE; j++) {
      message[i] = (message[i] + key[j]) % 256;
    }
  }
}

// Function to decrypt the message
void decrypt_message() {
  int i, j;
  for (i = 0; i < MESSAGE_SIZE; i++) {
    for (j = 0; j < KEY_SIZE; j++) {
      message[i] = (message[i] - key[j]) % 256;
    }
  }
}

int main() {
  // Generate a random key
  generate_key();

  // Ask the user for the message
  printf("Enter a message (up to 256 characters): ");
  fgets(message, MESSAGE_SIZE, stdin);

  // Encrypt the message
  encrypt_message();

  // Print the encrypted message
  printf("Encrypted message: ");
  for (int i = 0; i < MESSAGE_SIZE; i++) {
    printf("%c", message[i]);
  }
  printf("\n");

  // Ask the user if they want to decrypt the message
  printf("Do you want to decrypt the message? (y/n): ");
  char response = getchar();
  if (response == 'y') {
    // Decrypt the message
    decrypt_message();

    // Print the decrypted message
    printf("Decrypted message: ");
    for (int i = 0; i < MESSAGE_SIZE; i++) {
      printf("%c", message[i]);
    }
    printf("\n");
  }

  return 0;
}