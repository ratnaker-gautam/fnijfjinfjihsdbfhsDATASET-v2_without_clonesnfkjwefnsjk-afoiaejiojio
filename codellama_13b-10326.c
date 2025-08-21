//Code Llama-13B DATASET v1.0 Category: Encryption ; Style: secure
/*
 * C Encryption Example Program in a Secure Style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>

#define BUFFER_SIZE 1024

void encrypt(unsigned char *plaintext, unsigned char *key, unsigned char *ciphertext) {
    EVP_CIPHER_CTX *ctx;
    int len;

    /* Create and initialize the context */
    ctx = EVP_CIPHER_CTX_new();
    EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, NULL);

    /* Provide the message to be encrypted, and obtain the encrypted output */
    EVP_EncryptUpdate(ctx, ciphertext, &len, plaintext, strlen(plaintext));

    /* Clean up */
    EVP_CIPHER_CTX_free(ctx);
}

void decrypt(unsigned char *ciphertext, unsigned char *key, unsigned char *plaintext) {
    EVP_CIPHER_CTX *ctx;
    int len;

    /* Create and initialize the context */
    ctx = EVP_CIPHER_CTX_new();
    EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, NULL);

    /* Provide the ciphertext and obtain the decrypted output */
    EVP_DecryptUpdate(ctx, plaintext, &len, ciphertext, strlen(ciphertext));

    /* Clean up */
    EVP_CIPHER_CTX_free(ctx);
}

int main() {
    unsigned char plaintext[] = "Hello, world!";
    unsigned char key[] = "0123456789abcdef";
    unsigned char ciphertext[BUFFER_SIZE];
    unsigned char decrypted[BUFFER_SIZE];

    /* Encrypt the message */
    encrypt(plaintext, key, ciphertext);

    /* Decrypt the message */
    decrypt(ciphertext, key, decrypted);

    /* Print the original and decrypted messages */
    printf("Original message: %s\n", plaintext);
    printf("Decrypted message: %s\n", decrypted);

    return 0;
}