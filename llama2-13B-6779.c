//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MESSAGE_LENGTH 1024
#define MAX_KEY_LENGTH 32

// Function to encrypt a message using a Caesar cipher
void encrypt(char *message, int key) {
  int i, j;
  for (i = 0; i < strlen(message); i++) {
    j = (message[i] + key) % 26;
    if (j > 90) {
      j = j - 26;
    }
    message[i] = j + 'A';
  }
}

// Function to decrypt a message using a Caesar cipher
void decrypt(char *message, int key) {
  int i, j;
  for (i = 0; i < strlen(message); i++) {
    j = (message[i] - 'A') % 26;
    if (j < 0) {
      j = j + 26;
    }
    message[i] = j + 'A';
  }
}

int main() {
  // Prompt user for message and key
  printf("Enter a message (max length: %d): ", MAX_MESSAGE_LENGTH);
  char message[MAX_MESSAGE_LENGTH];
  scanf("%s", message);
  printf("Enter a key (max length: %d): ", MAX_KEY_LENGTH);
  int key = atoi(scanf("%d", NULL));

  // Encrypt the message
  encrypt(message, key);

  // Print the encrypted message
  printf("Encrypted message: %s\n", message);

  // Prompt user to enter the key again to decrypt
  printf("Enter the key again to decrypt: ");
  scanf("%d", &key);

  // Decrypt the message
  decrypt(message, key);

  // Print the decrypted message
  printf("Decrypted message: %s\n", message);

  return 0;
}