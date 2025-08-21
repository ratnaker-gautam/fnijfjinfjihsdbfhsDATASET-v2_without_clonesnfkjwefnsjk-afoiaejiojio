//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MESSAGE_LENGTH 100
#define MAX_KEY_LENGTH 20

// Define the encryption function
void encrypt(char *message, char *key) {
  int i, j;
  char temp;

  // Shuffle the message
  for (i = 0; i < strlen(message); i++) {
    j = rand() % strlen(message);
    temp = message[i];
    message[i] = message[j];
    message[j] = temp;
  }

  // Encrypt the message using the key
  for (i = 0; i < strlen(message); i++) {
    temp = message[i];
    if (temp >= 'a' && temp <= 'z') {
      temp = (temp + key[i] - 'a') % 26;
    } else if (temp >= 'A' && temp <= 'Z') {
      temp = (temp + key[i] - 'A') % 26;
    }
    message[i] = temp;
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
  encrypt(message, key);

  // Print the encrypted message
  printf("Encrypted message: %s\n", message);

  return 0;
}