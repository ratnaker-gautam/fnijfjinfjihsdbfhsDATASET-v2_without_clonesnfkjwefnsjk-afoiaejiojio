//GEMINI-pro DATASET v1.0 Category: Modern Encryption ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>
#include <openssl/aes.h>

// Key and initialization vector (IV)
unsigned char key[] = "0123456789ABCDEF";
unsigned char iv[] = "ABCDEF0123456789";

// Encrypt data
void encrypt(unsigned char *plaintext, int plaintext_len, unsigned char *ciphertext) {
    EVP_CIPHER_CTX *ctx;
    int ciphertext_len;

    // Create and initialize the context
    ctx = EVP_CIPHER_CTX_new();
    EVP_EncryptInit_ex(ctx, EVP_aes_128_cbc(), NULL, key, iv);

    // Encrypt the data
    EVP_EncryptUpdate(ctx, ciphertext, &ciphertext_len, plaintext, plaintext_len);
    EVP_EncryptFinal_ex(ctx, ciphertext + ciphertext_len, &ciphertext_len);

    // Clean up
    EVP_CIPHER_CTX_free(ctx);
}

// Decrypt data
void decrypt(unsigned char *ciphertext, int ciphertext_len, unsigned char *plaintext) {
    EVP_CIPHER_CTX *ctx;
    int plaintext_len;

    // Create and initialize the context
    ctx = EVP_CIPHER_CTX_new();
    EVP_DecryptInit_ex(ctx, EVP_aes_128_cbc(), NULL, key, iv);

    // Decrypt the data
    EVP_DecryptUpdate(ctx, plaintext, &plaintext_len, ciphertext, ciphertext_len);
    EVP_DecryptFinal_ex(ctx, plaintext + plaintext_len, &plaintext_len);

    // Clean up
    EVP_CIPHER_CTX_free(ctx);
}

int main() {
    unsigned char plaintext[] = "Hello, world!";
    unsigned char ciphertext[1024];
    int plaintext_len = strlen(plaintext);
    int ciphertext_len;

    // Encrypt the data
    encrypt(plaintext, plaintext_len, ciphertext);
    ciphertext_len = strlen(ciphertext);

    // Print the ciphertext
    printf("Ciphertext: %s\n", ciphertext);

    // Decrypt the data
    decrypt(ciphertext, ciphertext_len, plaintext);

    // Print the plaintext
    printf("Plaintext: %s\n", plaintext);

    return 0;
}