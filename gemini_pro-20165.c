//GEMINI-pro DATASET v1.0 Category: Modern Encryption ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>
#include <openssl/aes.h>

// Function to encrypt a string using AES-256
int encrypt(unsigned char *plaintext, int plaintext_len, unsigned char *key,
            unsigned char *iv, unsigned char *ciphertext) {
  // Create an AES-256 cipher context
  AES_KEY enc_key;

  // Set the encryption key
  AES_set_encrypt_key(key, 256, &enc_key);

  // Encrypt the plaintext
  AES_cbc_encrypt(plaintext, ciphertext, plaintext_len, &enc_key, iv, AES_ENCRYPT);

  // Return the length of the ciphertext
  return plaintext_len;
}

// Function to decrypt a string using AES-256
int decrypt(unsigned char *ciphertext, int ciphertext_len, unsigned char *key,
            unsigned char *iv, unsigned char *plaintext) {
  // Create an AES-256 cipher context
  AES_KEY dec_key;

  // Set the decryption key
  AES_set_decrypt_key(key, 256, &dec_key);

  // Decrypt the ciphertext
  AES_cbc_encrypt(ciphertext, plaintext, ciphertext_len, &dec_key, iv, AES_DECRYPT);

  // Return the length of the plaintext
  return ciphertext_len;
}

// Function to generate a random key
void generate_key(unsigned char *key) {
  // Generate a random key
  RAND_bytes(key, AES_BLOCK_SIZE);
}

// Function to generate a random IV
void generate_iv(unsigned char *iv) {
  // Generate a random IV
  RAND_bytes(iv, AES_BLOCK_SIZE);
}

// Function to print a hex string
void print_hex(unsigned char *str, int len) {
  for (int i = 0; i < len; i++) {
    printf("%02x", str[i]);
  }
  printf("\n");
}

int main() {
  // Plaintext to be encrypted
  unsigned char plaintext[] = "Hello, world!";

  // Key to be used for encryption
  unsigned char key[AES_BLOCK_SIZE];

  // Generate a random key
  generate_key(key);

  // IV to be used for encryption
  unsigned char iv[AES_BLOCK_SIZE];

  // Generate a random IV
  generate_iv(iv);

  // Encrypted ciphertext
  unsigned char ciphertext[AES_BLOCK_SIZE * 2];

  // Encrypt the plaintext
  int ciphertext_len = encrypt(plaintext, strlen(plaintext), key, iv, ciphertext);

  // Decrypted plaintext
  unsigned char decrypted_plaintext[AES_BLOCK_SIZE * 2];

  // Decrypt the ciphertext
  int decrypted_plaintext_len =
      decrypt(ciphertext, ciphertext_len, key, iv, decrypted_plaintext);

  // Print the original plaintext
  printf("Original plaintext: %s\n", plaintext);

  // Print the encrypted ciphertext
  printf("Encrypted ciphertext: ");
  print_hex(ciphertext, ciphertext_len);

  // Print the decrypted plaintext
  printf("Decrypted plaintext: %s\n", decrypted_plaintext);

  return 0;
}