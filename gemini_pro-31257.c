//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CIPHER_KEY "YOUR_SECRET_KEY"

// XOR encryption function
char* xor_encrypt(char* plaintext) {
  int key_len = strlen(CIPHER_KEY);
  char* ciphertext = malloc(strlen(plaintext) + 1);
  for (int i = 0; i < strlen(plaintext); i++) {
    ciphertext[i] = plaintext[i] ^ CIPHER_KEY[i % key_len];
  }
  ciphertext[strlen(plaintext)] = '\0';
  return ciphertext;
}

// XOR decryption function
char* xor_decrypt(char* ciphertext) {
  int key_len = strlen(CIPHER_KEY);
  char* plaintext = malloc(strlen(ciphertext) + 1);
  for (int i = 0; i < strlen(ciphertext); i++) {
    plaintext[i] = ciphertext[i] ^ CIPHER_KEY[i % key_len];
  }
  plaintext[strlen(ciphertext)] = '\0';
  return plaintext;
}

// Vigenere encryption function
char* vigenere_encrypt(char* plaintext, char* key) {
  int key_len = strlen(key);
  char* ciphertext = malloc(strlen(plaintext) + 1);
  for (int i = 0; i < strlen(plaintext); i++) {
    int key_idx = i % key_len;
    char key_char = key[key_idx];
    int shift_amount = key_char - 'a';
    ciphertext[i] = (plaintext[i] - 'a' + shift_amount) % 26 + 'a';
  }
  ciphertext[strlen(plaintext)] = '\0';
  return ciphertext;
}

// Vigenere decryption function
char* vigenere_decrypt(char* ciphertext, char* key) {
  int key_len = strlen(key);
  char* plaintext = malloc(strlen(ciphertext) + 1);
  for (int i = 0; i < strlen(ciphertext); i++) {
    int key_idx = i % key_len;
    char key_char = key[key_idx];
    int shift_amount = key_char - 'a';
    plaintext[i] = (ciphertext[i] - 'a' - shift_amount + 26) % 26 + 'a';
  }
  plaintext[strlen(ciphertext)] = '\0';
  return plaintext;
}

// Caesar encryption function
char* caesar_encrypt(char* plaintext, int shift) {
  char* ciphertext = malloc(strlen(plaintext) + 1);
  for (int i = 0; i < strlen(plaintext); i++) {
    ciphertext[i] = (plaintext[i] + shift - 'a') % 26 + 'a';
  }
  ciphertext[strlen(plaintext)] = '\0';
  return ciphertext;
}

// Caesar decryption function
char* caesar_decrypt(char* ciphertext, int shift) {
  char* plaintext = malloc(strlen(ciphertext) + 1);
  for (int i = 0; i < strlen(ciphertext); i++) {
    plaintext[i] = (ciphertext[i] - shift - 'a' + 26) % 26 + 'a';
  }
  plaintext[strlen(ciphertext)] = '\0';
  return plaintext;
}

int main() {
  // Sample plaintext
  char* plaintext = "The quick brown fox jumps over the lazy dog";

  // Encrypt using XOR
  char* ciphertext_xor = xor_encrypt(plaintext);
  printf("XOR ciphertext: %s\n", ciphertext_xor);

  // Decrypt using XOR
  char* plaintext_xor = xor_decrypt(ciphertext_xor);
  printf("XOR plaintext: %s\n\n", plaintext_xor);

  // Encrypt using Vigenere with key "SECRET"
  char* ciphertext_vigenere = vigenere_encrypt(plaintext, "SECRET");
  printf("Vigenere ciphertext: %s\n", ciphertext_vigenere);

  // Decrypt using Vigenere with key "SECRET"
  char* plaintext_vigenere = vigenere_decrypt(ciphertext_vigenere, "SECRET");
  printf("Vigenere plaintext: %s\n\n", plaintext_vigenere);

  // Encrypt using Caesar with shift 3
  char* ciphertext_caesar = caesar_encrypt(plaintext, 3);
  printf("Caesar ciphertext: %s\n", ciphertext_caesar);

  // Decrypt using Caesar with shift 3
  char* plaintext_caesar = caesar_decrypt(ciphertext_caesar, 3);
  printf("Caesar plaintext: %s\n", plaintext_caesar);

  free(ciphertext_xor);
  free(ciphertext_vigenere);
  free(ciphertext_caesar);
  return 0;
}