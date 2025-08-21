//Code Llama-13B DATASET v1.0 Category: Cryptography Implementation ; Style: secure
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <openssl/evp.h>
#include <openssl/err.h>

#define BUF_SIZE 1024
#define KEY_SIZE 32

void handleErrors(void) {
  ERR_print_errors_fp(stderr);
  abort();
}

int encrypt(unsigned char *plaintext, int plaintext_len, unsigned char *key, unsigned char *iv, unsigned char *ciphertext) {
  EVP_CIPHER_CTX *ctx;

  int len;

  /* Create and initialise the context */
  if(!(ctx = EVP_CIPHER_CTX_new())) handleErrors();

  /* Initialise the encryption operation. */
  if(1 != EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv)) handleErrors();

  /* Provide the message to be encrypted, and obtain the encrypted output. */
  if(1 != EVP_EncryptUpdate(ctx, ciphertext, &len, plaintext, plaintext_len)) handleErrors();

  /* Finalise the encryption. Further ciphertext bytes may be written at this stage. */
  if(1 != EVP_EncryptFinal_ex(ctx, ciphertext + len, &len)) handleErrors();

  /* Clean up */
  EVP_CIPHER_CTX_free(ctx);

  return len;
}

int decrypt(unsigned char *ciphertext, int ciphertext_len, unsigned char *key, unsigned char *iv, unsigned char *plaintext) {
  EVP_CIPHER_CTX *ctx;

  int len;

  /* Create and initialise the context */
  if(!(ctx = EVP_CIPHER_CTX_new())) handleErrors();

  /* Initialise the decryption operation. */
  if(1 != EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv)) handleErrors();

  /* Provide the message to be decrypted, and obtain the plaintext output. */
  if(1 != EVP_DecryptUpdate(ctx, plaintext, &len, ciphertext, ciphertext_len)) handleErrors();

  /* Finalise the decryption. Further plaintext bytes may be written at this stage. */
  if(1 != EVP_DecryptFinal_ex(ctx, plaintext + len, &len)) handleErrors();

  /* Clean up */
  EVP_CIPHER_CTX_free(ctx);

  return len;
}

int main() {
  unsigned char plaintext[BUF_SIZE] = "Hello, World!";
  unsigned char ciphertext[BUF_SIZE];
  unsigned char key[KEY_SIZE];
  unsigned char iv[KEY_SIZE];
  int len;

  /* Set the encryption and decryption key and iv */
  for(int i = 0; i < KEY_SIZE; i++) {
    key[i] = i;
    iv[i] = i;
  }

  /* Encrypt the plaintext */
  len = encrypt(plaintext, strlen((char *) plaintext), key, iv, ciphertext);

  /* Decrypt the ciphertext */
  len = decrypt(ciphertext, len, key, iv, plaintext);

  printf("Decrypted plaintext: %s\n", plaintext);

  return 0;
}