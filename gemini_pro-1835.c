//GEMINI-pro DATASET v1.0 Category: Encryption ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LEN 32

// Function to generate a random key
void generate_key(char *key, int key_len) {
  for (int i = 0; i < key_len; i++) {
    key[i] = (rand() % 26) + 'a';
  }
}

// Function to encrypt a message using the Vigenere cipher
void encrypt_vigenere(char *plaintext, int plaintext_len, char *key, int key_len, char *ciphertext) {
  for (int i = 0; i < plaintext_len; i++) {
    int key_index = i % key_len;
    int shift_amount = key[key_index] - 'a';
    ciphertext[i] = (plaintext[i] + shift_amount) % 26 + 'a';
  }
}

// Function to decrypt a message using the Vigenere cipher
void decrypt_vigenere(char *ciphertext, int ciphertext_len, char *key, int key_len, char *plaintext) {
  for (int i = 0; i < ciphertext_len; i++) {
    int key_index = i % key_len;
    int shift_amount = key[key_index] - 'a';
    plaintext[i] = (ciphertext[i] - shift_amount) % 26 + 'a';
  }
}

// Function to test the Vigenere cipher
int main() {
  // Generate a random key
  char key[MAX_KEY_LEN];
  generate_key(key, MAX_KEY_LEN);

  // Encrypt a message
  char plaintext[] = "Hello, world!";
  int plaintext_len = strlen(plaintext);
  char ciphertext[plaintext_len + 1];
  encrypt_vigenere(plaintext, plaintext_len, key, MAX_KEY_LEN, ciphertext);

  // Decrypt the message
  char decrypted_plaintext[plaintext_len + 1];
  decrypt_vigenere(ciphertext, plaintext_len, key, MAX_KEY_LEN, decrypted_plaintext);

  // Print the original, encrypted, and decrypted messages
  printf("Original message: %s\n", plaintext);
  printf("Encrypted message: %s\n", ciphertext);
  printf("Decrypted message: %s\n", decrypted_plaintext);

  return 0;
}