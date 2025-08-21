//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAESAR_SHIFT 3
#define VIGENERE_KEY "LEMON"

// A surrealist encryption function that combines Caesar cipher and Vigenere cipher
char* surreal_encrypt(char* plaintext) {
  // Allocate memory for the ciphertext
  char* ciphertext = malloc(strlen(plaintext) + 1);

  // Perform Caesar cipher
  for (int i = 0; i < strlen(plaintext); i++) {
    ciphertext[i] = plaintext[i] + CAESAR_SHIFT;
  }

  // Perform Vigenere cipher
  int key_index = 0;
  for (int i = 0; i < strlen(plaintext); i++) {
    ciphertext[i] += VIGENERE_KEY[key_index] - 'A';
    key_index = (key_index + 1) % strlen(VIGENERE_KEY);
  }

  // Terminate the string
  ciphertext[strlen(plaintext)] = '\0';

  return ciphertext;
}

// A surrealist decryption function that combines Caesar cipher and Vigenere cipher
char* surreal_decrypt(char* ciphertext) {
  // Allocate memory for the plaintext
  char* plaintext = malloc(strlen(ciphertext) + 1);

  // Perform Vigenere cipher decryption
  int key_index = 0;
  for (int i = 0; i < strlen(ciphertext); i++) {
    ciphertext[i] -= VIGENERE_KEY[key_index] - 'A';
    key_index = (key_index + 1) % strlen(VIGENERE_KEY);
  }

  // Perform Caesar cipher decryption
  for (int i = 0; i < strlen(ciphertext); i++) {
    plaintext[i] = ciphertext[i] - CAESAR_SHIFT;
  }

  // Terminate the string
  plaintext[strlen(ciphertext)] = '\0';

  return plaintext;
}

int main() {
  // A cryptic and surreal message to be encrypted
  char* plaintext = "The moon's ethereal glow casts shadows that dance with the wind, whispering secrets of a forgotten realm.";

  // Encrypt the message using the surreal encryption function
  char* ciphertext = surreal_encrypt(plaintext);

  // Display the encrypted message
  printf("The surreal ciphertext: %s\n", ciphertext);

  // Decrypt the ciphertext using the surreal decryption function
  char* decrypted_plaintext = surreal_decrypt(ciphertext);

  // Display the decrypted message
  printf("The decrypted plaintext: %s\n", decrypted_plaintext);

  // Free the allocated memory
  free(ciphertext);
  free(decrypted_plaintext);

  return 0;
}