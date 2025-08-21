//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024

// Define a function to encrypt a string
void encrypt(char *str) {
  int i, j, k;
  char c, d, e;

  for (i = 0; i < strlen(str); i++) {
    c = str[i];
    d = (c + 1) % 26;
    e = (d + 1) % 26;
    str[i] = e;
  }
}

// Define a function to decrypt a string
void decrypt(char *str) {
  int i, j, k;
  char c, d, e;

  for (i = 0; i < strlen(str); i++) {
    c = str[i];
    d = (c - 1) % 26;
    e = (d - 1) % 26;
    str[i] = e;
  }
}

int main() {
  // Define a string to encrypt and decrypt
  char str[] = "THE QUICK BROWN FOX JUMPS OVER THE LAZY DOG";

  // Encrypt the string
  encrypt(str);

  // Print the encrypted string
  printf("Encrypted string: %s\n", str);

  // Decrypt the string
  decrypt(str);

  // Print the decrypted string
  printf("Decrypted string: %s\n", str);

  return 0;
}