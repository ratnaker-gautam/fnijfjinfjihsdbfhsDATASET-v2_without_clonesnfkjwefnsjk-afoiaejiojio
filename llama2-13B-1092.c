//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: funny
#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_MESSAGE_LENGTH 100
#define MAX_KEY_LENGTH 20

// Define some silly encryption functions
void encrypt_message(char *message) {
  // Shuffle the message around for no good reason
  for (int i = 0; i < strlen(message); i++) {
    int random_index = rand() % strlen(message);
    char temp = message[i];
    message[i] = message[random_index];
    message[random_index] = temp;
  }
}

void decrypt_message(char *message) {
  // Shuffle the message back to its original state
  for (int i = 0; i < strlen(message); i++) {
    int random_index = rand() % strlen(message);
    char temp = message[i];
    message[i] = message[random_index];
    message[random_index] = temp;
  }
}

int main() {
  // Prompt the user for a message and a key
  printf("Enter a message (max %d characters): ", MAX_MESSAGE_LENGTH);
  char message[MAX_MESSAGE_LENGTH];
  fgets(message, MAX_MESSAGE_LENGTH, stdin);

  printf("Enter a key (max %d characters): ", MAX_KEY_LENGTH);
  char key[MAX_KEY_LENGTH];
  fgets(key, MAX_KEY_LENGTH, stdin);

  // Encrypt the message
  encrypt_message(message);

  // Print the encrypted message
  printf("Encrypted message: %s\n", message);

  // Decrypt the message (just for fun)
  decrypt_message(message);

  // Print the decrypted message
  printf("Decrypted message: %s\n", message);

  return 0;
}