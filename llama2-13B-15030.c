//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define KEY "The quick brown fox jumps over the lazy dog"

void encrypt(char *message) {
  int i, j, k;
  char c, d;

  for (i = 0; message[i] != '\0'; i++) {
    c = message[i];
    for (j = 0; j < strlen(KEY); j++) {
      if (c == KEY[j]) {
        d = KEY[j + 1];
        message[i] = d;
        break;
      }
    }
  }
}

void decrypt(char *message) {
  int i, j, k;
  char c, d;

  for (i = 0; message[i] != '\0'; i++) {
    c = message[i];
    for (j = 0; j < strlen(KEY); j++) {
      if (c == KEY[j]) {
        d = KEY[j - 1];
        message[i] = d;
        break;
      }
    }
  }
}

int main() {
  char message[] = "Hello World!";

  // Encrypt the message
  encrypt(message);

  // Print the encrypted message
  printf("Encrypted message: %s\n", message);

  // Decrypt the message
  decrypt(message);

  // Print the decrypted message
  printf("Decrypted message: %s\n", message);

  return 0;
}