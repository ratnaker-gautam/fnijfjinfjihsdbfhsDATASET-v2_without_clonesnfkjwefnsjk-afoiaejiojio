//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 1024

void encrypt(char *message, int key) {
  int i, j, k;
  char temp;

  // Base case: if the message is empty, return it as is
  if (*message == '\0') {
    return;
  }

  // Recursive case: if the message has at least one character,
  // recursively encrypt each character and concatenate the results
  for (i = 0; message[i] != '\0'; i++) {
    temp = message[i];

    // Shift the key by one position for each character
    key = (key + 1) % 26;

    // Encrypt the character using the key
    for (j = 0; j < 26; j++) {
      if (key == j) {
        temp = temp + ('a' - 'A');
      } else {
        temp = temp + ('z' - 'Z');
      }
    }

    // Recursively encrypt the rest of the message
    encrypt(message + i + 1, key);

    // Append the encrypted character to the result
    message[i] = temp;
  }
}

int main() {
  char message[] = "Hello, World!";
  int key = 12;

  // Encrypt the message
  encrypt(message, key);

  // Print the encrypted message
  printf("%s\n", message);

  return 0;
}