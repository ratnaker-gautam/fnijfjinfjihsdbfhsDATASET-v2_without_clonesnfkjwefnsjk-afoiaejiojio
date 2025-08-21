//GEMINI-pro DATASET v1.0 Category: Encryption ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

// Forward declarations
int encrypt(char *plaintext, char *ciphertext, char *key);
int decrypt(char *ciphertext, char *plaintext, char *key);

int main() {
  char plaintext[BUFFER_SIZE];
  char ciphertext[BUFFER_SIZE];
  char key[BUFFER_SIZE];

  // Get the plaintext from the user
  printf("Enter the plaintext: ");
  fgets(plaintext, BUFFER_SIZE, stdin);

  // Get the key from the user
  printf("Enter the key: ");
  fgets(key, BUFFER_SIZE, stdin);

  // Encrypt the plaintext
  if (encrypt(plaintext, ciphertext, key) == -1) {
    printf("Error encrypting the plaintext.\n");
    return EXIT_FAILURE;
  }

  // Decrypt the ciphertext
  if (decrypt(ciphertext, plaintext, key) == -1) {
    printf("Error decrypting the ciphertext.\n");
    return EXIT_FAILURE;
  }

  // Print the decrypted plaintext
  printf("The decrypted plaintext is: %s\n", plaintext);

  return EXIT_SUCCESS;
}

int encrypt(char *plaintext, char *ciphertext, char *key) {
  int i, j;
  int plaintext_length = strlen(plaintext);
  int key_length = strlen(key);

  // Check if the key is long enough
  if (key_length < plaintext_length) {
    printf("The key is too short.\n");
    return -1;
  }

  // Encrypt the plaintext
  for (i = 0, j = 0; i < plaintext_length; i++) {
    ciphertext[i] = plaintext[i] ^ key[j];
    j = (j + 1) % key_length;
  }

  // Add a null-terminator to the ciphertext
  ciphertext[plaintext_length] = '\0';

  return 0;
}

int decrypt(char *ciphertext, char *plaintext, char *key) {
  int i, j;
  int ciphertext_length = strlen(ciphertext);
  int key_length = strlen(key);

  // Check if the key is long enough
  if (key_length < ciphertext_length) {
    printf("The key is too short.\n");
    return -1;
  }

  // Decrypt the ciphertext
  for (i = 0, j = 0; i < ciphertext_length; i++) {
    plaintext[i] = ciphertext[i] ^ key[j];
    j = (j + 1) % key_length;
  }

  // Add a null-terminator to the plaintext
  plaintext[ciphertext_length] = '\0';

  return 0;
}