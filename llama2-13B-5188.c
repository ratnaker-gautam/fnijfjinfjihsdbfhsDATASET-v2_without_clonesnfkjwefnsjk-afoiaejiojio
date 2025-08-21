//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MESSAGE_LENGTH 50
#define MAX_KEY_LENGTH 20

// Definition of the encryption function
void encrypt(char *message, char *key) {
  int i, j, k;
  char c, d, e, f;

  // Generate a random key
  srand(time(NULL));
  for (i = 0; i < MAX_KEY_LENGTH; i++) {
    key[i] = (char)rand() % 26 + 'A';
  }

  // Initialize the encrypted message
  for (i = 0; i < MAX_MESSAGE_LENGTH; i++) {
    message[i] = '?';
  }

  // Encryption loop
  for (i = 0; i < MAX_MESSAGE_LENGTH; i++) {
    c = message[i];

    // Shift the letter by the corresponding position in the key
    for (j = 0; j < MAX_KEY_LENGTH; j++) {
      k = (int)key[j] - 'A';
      e = (c + k) % 26;
      f = (e >= 'A') ? e - 'A' : e + 'Z' - 'A';
      message[i] = f;
    }
  }
}

int main() {
  char message[MAX_MESSAGE_LENGTH];
  char key[MAX_KEY_LENGTH];

  // Ask the user for the message and key
  printf("Enter your message (max %d characters): ", MAX_MESSAGE_LENGTH);
  fgets(message, MAX_MESSAGE_LENGTH, stdin);
  printf("Enter your key (max %d characters): ", MAX_KEY_LENGTH);
  fgets(key, MAX_KEY_LENGTH, stdin);

  // Encrypt the message
  encrypt(message, key);

  // Print the encrypted message
  printf("Encrypted message: ");
  for (int i = 0; i < MAX_MESSAGE_LENGTH; i++) {
    printf("%c", message[i]);
  }
  printf("\n");

  return 0;
}