//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MESSAGE_LENGTH 50
#define MAX_KEY_LENGTH 20

// Define a function to encrypt a message
void encrypt_message(char *message, char *key) {
  int i, j, k;
  char temp;

  // Check if the message is empty
  if (message[0] == '\0') {
    printf("Error: No message to encrypt! :(");
    return;
  }

  // Check if the key is empty
  if (key[0] == '\0') {
    printf("Error: No key to encrypt with! :O");
    return;
  }

  // Initialize the ciphertext array
  char ciphertext[MAX_MESSAGE_LENGTH];

  // Loop through each character of the message
  for (i = 0; i < strlen(message); i++) {
    // Get the current character of the message
    char curr_char = message[i];

    // If the character is a letter, shift it by the corresponding position
    // in the key (A -> 0, B -> 1, C -> 2, etc.)
    if (isalpha(curr_char)) {
      int shift = (tolower(curr_char) - 'a') + (key[i % strlen(key)] - 'a');
      ciphertext[i] = (shift % 26) + 'a';
    }

    // If the character is a space, leave it unchanged
    else if (curr_char == ' '){
      ciphertext[i] = curr_char;
    }

    // If the character is a special character, substitute it with a random character
    else {
      // Generate a random character using srand and rand
      int random_char = rand() % 26 + 'a';
      ciphertext[i] = random_char;
    }
  }

  // Print the encrypted message
  printf("Encrypted message: %s\n", ciphertext);
}

// Define a function to decrypt a message
void decrypt_message(char *message, char *key) {
  int i, j, k;
  char temp;

  // Check if the message is empty
  if (message[0] == '\0') {
    printf("Error: No message to decrypt! :(");
    return;
  }

  // Check if the key is empty
  if (key[0] == '\0') {
    printf("Error: No key to decrypt with! :O");
    return;
  }

  // Initialize the plaintext array
  char plaintext[MAX_MESSAGE_LENGTH];

  // Loop through each character of the message
  for (i = 0; i < strlen(message); i++) {
    // Get the current character of the message
    char curr_char = message[i];

    // If the character is a letter, shift it back to its original position
    // in the alphabet (A -> 0, B -> 1, C -> 2, etc.)
    if (isalpha(curr_char)) {
      int shift = (tolower(curr_char) - 'a') - (key[i % strlen(key)] - 'a');
      plaintext[i] = (shift % 26) + 'a';
    }

    // If the character is a space, leave it unchanged
    else if (curr_char == ' '){
      plaintext[i] = curr_char;
    }

    // If the character is a special character, substitute it with a random character
    else {
      // Generate a random character using srand and rand
      int random_char = rand() % 26 + 'a';
      plaintext[i] = random_char;
    }
  }

  // Print the decrypted message
  printf("Decrypted message: %s\n", plaintext);
}

int main() {
  char message[] = "Hello, how are you?";
  char key[] = "hello";

  // Encrypt the message
  encrypt_message(message, key);

  // Decrypt the message
  decrypt_message(message, key);

  return 0;
}