//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: lively
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MESSAGE_LENGTH 100
#define MAX_KEY_LENGTH 20

// Function to encrypt a message
void encrypt_message(char *message, char *key) {
  int i, j, k;
  char encrypted_char;

  // Loop through each character in the message
  for (i = 0; message[i] != '\0'; i++) {
    // Calculate the position of the character in the key
    j = 0;
    while (key[j] != '\0') {
      if (message[i] == key[j]) {
        // If the character in the message matches the character in the key,
        // encrypt the character using the corresponding position in the key
        encrypted_char = (char)((message[i] - 'a') + (key[j] - 'a') * 5);
        break;
      }
      j++;
    }
    // If the character in the message does not match any character in the key,
    // use the previous encryption value as the new encryption value
    if (j == MAX_KEY_LENGTH) {
      encrypted_char = encrypted_char % 26 + 'a';
    }
    // Encrypt the character and print it
    printf("%c", encrypted_char);
  }
}

// Function to decrypt a message
void decrypt_message(char *message, char *key) {
  int i, j, k;
  char decrypted_char;

  // Loop through each character in the message
  for (i = 0; message[i] != '\0'; i++) {
    // Calculate the position of the character in the key
    j = 0;
    while (key[j] != '\0') {
      if (message[i] == key[j]) {
        // If the character in the message matches the character in the key,
        // decrypt the character using the corresponding position in the key
        decrypted_char = (char)((message[i] - 'a') - (key[j] - 'a') * 5);
        break;
      }
      j++;
    }
    // If the character in the message does not match any character in the key,
    // use the previous decryption value as the new decryption value
    if (j == MAX_KEY_LENGTH) {
      decrypted_char = decrypted_char % 26 + 'a';
    }
    // Decrypt the character and print it
    printf("%c", decrypted_char);
  }
}

int main() {
  char message[MAX_MESSAGE_LENGTH];
  char key[MAX_KEY_LENGTH];

  // Ask the user for the message and key
  printf("Enter a message (up to %d characters): ", MAX_MESSAGE_LENGTH);
  fgets(message, MAX_MESSAGE_LENGTH, stdin);
  printf("Enter a key (up to %d characters): ", MAX_KEY_LENGTH);
  fgets(key, MAX_KEY_LENGTH, stdin);

  // Encrypt the message
  encrypt_message(message, key);

  // Decrypt the message
  decrypt_message(message, key);

  return 0;
}