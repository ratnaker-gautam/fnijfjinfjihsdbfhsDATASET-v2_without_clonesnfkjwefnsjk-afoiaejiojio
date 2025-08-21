//LLAMA2-13B DATASET v1.0 Category: Modern Encryption ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define PASSWORD "SURPRISING_SECRET"
#define MAX_MESSAGE_LENGTH 1024

void encryption(char *message, char *key) {
  int i, j, k;
  char encrypted_message[MAX_MESSAGE_LENGTH];

  // Step 1: Generate a random key
  srand(time(NULL));
  key[0] = 'A' + (rand() % 26);
  for (i = 1; i < strlen(key); i++) {
    key[i] = 'A' + (rand() % 26);
  }

  // Step 2: Encrypt the message
  for (i = 0; i < strlen(message); i++) {
    j = (rand() % strlen(key)) + 1;
    encrypted_message[i] = message[j];
  }

  // Step 3: Shuffle the encrypted message
  for (i = 0; i < strlen(encrypted_message); i++) {
    k = (rand() % strlen(encrypted_message)) + 1;
    char temp = encrypted_message[i];
    encrypted_message[i] = encrypted_message[k];
    encrypted_message[k] = temp;
  }

  // Step 4: Print the encrypted message
  printf("Encrypted message: %s\n", encrypted_message);
}

int main() {
  char message[MAX_MESSAGE_LENGTH];
  char key[MAX_MESSAGE_LENGTH];

  // Ask the user for the message and key
  printf("Enter your message: ");
  fgets(message, MAX_MESSAGE_LENGTH, stdin);
  printf("Enter your key: ");
  fgets(key, MAX_MESSAGE_LENGTH, stdin);

  // Encrypt the message
  encryption(message, key);

  return 0;
}