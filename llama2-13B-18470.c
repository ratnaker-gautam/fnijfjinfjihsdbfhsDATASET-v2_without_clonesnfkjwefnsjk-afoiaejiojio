//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MESSAGE_LENGTH 1024
#define MAX_KEY_LENGTH 256

// Define a custom encryption function
void encrypt(char *message, int key) {
  int i, j;
  char c, d;

  // Shuffle the message characters
  for (i = 0; i < strlen(message); i++) {
    c = message[i];
    j = (rand() % strlen(message)) + i;
    message[j] = c;
  }

  // XOR the message with the key
  for (i = 0; i < strlen(message); i++) {
    c = message[i];
    d = (c ^ key) + 32; // Add 32 to avoid negative numbers
    message[i] = d;
  }
}

int main() {
  char message[MAX_MESSAGE_LENGTH];
  char key[MAX_KEY_LENGTH];
  int key_len;

  // Get the message and key from the user
  printf("Enter a message (max %d characters): ", MAX_MESSAGE_LENGTH);
  fgets(message, MAX_MESSAGE_LENGTH, stdin);
  message[strcspn(message, "\n")] = 0; // Trim the newline

  printf("Enter a key (max %d characters): ", MAX_KEY_LENGTH);
  fgets(key, MAX_KEY_LENGTH, stdin);
  key[strcspn(key, "\n")] = 0; // Trim the newline

  // Check the key length
  key_len = strlen(key);
  if (key_len < 1 || key_len > MAX_KEY_LENGTH) {
    printf("Invalid key length (must be between 1 and %d)\n", MAX_KEY_LENGTH);
    return 1;
  }

  // Encrypt the message
  encrypt(message, key_len);

  // Print the encrypted message
  printf("Encrypted message: %s\n", message);

  return 0;
}