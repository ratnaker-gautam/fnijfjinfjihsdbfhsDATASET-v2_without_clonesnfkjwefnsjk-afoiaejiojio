//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: happy
#include <stdio.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define MESSAGE_SIZE 256

// Define a function to generate a random key
void generate_key(char *key) {
  int i;
  for (i = 0; i < KEY_SIZE; i++) {
    key[i] = 'a' + (rand() % 26);
  }
}

// Define a function to encrypt the message
void encrypt_message(char *message, char *key) {
  int i, j;
  for (i = 0; i < MESSAGE_SIZE; i++) {
    // XOR the message with the key
    message[i] = message[i] ^ key[i % KEY_SIZE];
  }
}

// Define a function to decrypt the message
void decrypt_message(char *message, char *key) {
  int i, j;
  for (i = 0; i < MESSAGE_SIZE; i++) {
    // XOR the message with the key (in reverse)
    message[i] = message[i] ^ (key[KEY_SIZE - 1 - i % KEY_SIZE] - 'a');
  }
}

int main() {
  // Generate a random key
  char key[KEY_SIZE];
  generate_key(key);

  // Prompt the user for the message
  char message[MESSAGE_SIZE];
  printf("Enter a message (up to 256 characters): ");
  fgets(message, MESSAGE_SIZE, stdin);

  // Encrypt the message
  encrypt_message(message, key);

  // Print the encrypted message
  printf("Encrypted message: ");
  for (int i = 0; i < MESSAGE_SIZE; i++) {
    printf("%c", message[i]);
  }
  printf("\n");

  // Decrypt the message
  decrypt_message(message, key);

  // Print the decrypted message
  printf("Decrypted message: ");
  for (int i = 0; i < MESSAGE_SIZE; i++) {
    printf("%c", message[i]);
  }
  printf("\n");

  return 0;
}