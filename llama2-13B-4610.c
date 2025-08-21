//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define PASSWORD "Hello, world!"
#define KEY "Super secret decoder ring!"

// Function to encrypt a message
void encrypt_message(char *message) {
  int i, j;
  char encrypted_message[50];

  // Loop through each character in the message
  for (i = 0; i < strlen(message); i++) {
    // Check if the current character is a letter
    if (isalpha(message[i])) {
      // If it is, use the key to encrypt it
      for (j = 0; j < strlen(KEY); j++) {
        // Shift the letter by the corresponding position in the key
        encrypted_message[i] = (message[i] + KEY[j]) % 26;
      }
    } else {
      // If it's a number, just copy it over
      encrypted_message[i] = message[i];
    }
  }

  // Print the encrypted message
  printf("Encrypted message: %s\n", encrypted_message);
}

// Function to decrypt a message
void decrypt_message(char *message) {
  int i, j;
  char decrypted_message[50];

  // Loop through each character in the message
  for (i = 0; i < strlen(message); i++) {
    // Check if the current character is a letter
    if (isalpha(message[i])) {
      // If it is, use the key to decrypt it
      for (j = 0; j < strlen(KEY); j++) {
        // Shift the letter by the corresponding position in the key
        decrypted_message[i] = (message[i] - KEY[j]) % 26;
      }
    } else {
      // If it's a number, just copy it over
      decrypted_message[i] = message[i];
    }
  }

  // Print the decrypted message
  printf("Decrypted message: %s\n", decrypted_message);
}

int main() {
  srand(time(NULL));

  // Prompt the user for a message
  printf("Enter a message: ");
  char message[50];
  fgets(message, 50, stdin);

  // Encrypt the message
  encrypt_message(message);

  // Decrypt the message
  decrypt_message(message);

  return 0;
}