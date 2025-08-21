//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: protected
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int encrypt(unsigned char *plaintext, int plaintext_len, unsigned char *key,
            unsigned char *iv, unsigned char *ciphertext) {
  EVP_CIPHER_CTX *ctx;

  int ciphertext_len;

  /* Create and initialise the context */
  if (!(ctx = EVP_CIPHER_CTX_new())) {
    return -1;
  }

  /* Initialise the encryption operation. */
  if (1 != EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv)) {
    return -1;
  }

  /* Encrypt the plaintext */
  if (1 != EVP_EncryptUpdate(ctx, ciphertext, &ciphertext_len, plaintext,
                            plaintext_len)) {
    return -1;
  }

  /* Finalise the encryption. */
  if (1 != EVP_EncryptFinal_ex(ctx, ciphertext + ciphertext_len,
                              &ciphertext_len)) {
    return -1;
  }

  /* Clean up */
  EVP_CIPHER_CTX_free(ctx);

  return ciphertext_len;
}

int decrypt(unsigned char *ciphertext, int ciphertext_len, unsigned char *key,
            unsigned char *iv, unsigned char *plaintext) {
  EVP_CIPHER_CTX *ctx;

  int plaintext_len;

  /* Create and initialise the context */
  if (!(ctx = EVP_CIPHER_CTX_new())) {
    return -1;
  }

  /* Initialise the decryption operation. */
  if (1 != EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv)) {
    return -1;
  }

  /* Decrypt the ciphertext */
  if (1 != EVP_DecryptUpdate(ctx, plaintext, &plaintext_len, ciphertext,
                            ciphertext_len)) {
    return -1;
  }

  /* Finalise the decryption. */
  if (1 != EVP_DecryptFinal_ex(ctx, plaintext + plaintext_len, &plaintext_len)) {
    return -1;
  }

  /* Clean up */
  EVP_CIPHER_CTX_free(ctx);

  return plaintext_len;
}

int main() {
  /* Generate a random key and IV */
  unsigned char key[32];
  unsigned char iv[16];
  if (!RAND_bytes(key, sizeof(key)) || !RAND_bytes(iv, sizeof(iv))) {
    return -1;
  }

  /* Encrypt the plaintext */
  unsigned char plaintext[] = "Hello, world!";
  unsigned char ciphertext[1024];
  int ciphertext_len = encrypt(plaintext, strlen(plaintext), key, iv, ciphertext);
  if (ciphertext_len < 0) {
    return -1;
  }

  /* Decrypt the ciphertext */
  unsigned char decryptedtext[1024];
  int decryptedtext_len =
      decrypt(ciphertext, ciphertext_len, key, iv, decryptedtext);
  if (decryptedtext_len < 0) {
    return -1;
  }

  /* Print the decrypted text */
  printf("Decrypted text: %s\n", decryptedtext);

  return 0;
}