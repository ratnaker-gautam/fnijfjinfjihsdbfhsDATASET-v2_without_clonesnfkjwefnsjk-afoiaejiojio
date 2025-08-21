//Code Llama-13B DATASET v1.0 Category: Cryptography Implementation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <openssl/sha.h>
#include <openssl/aes.h>
#include <openssl/evp.h>

#define BUF_SIZE 1024

// Function to encrypt a string using AES-256-CBC
void encrypt_string(const char *plaintext, char *ciphertext, const char *key) {
    // Create an AES-256-CBC context
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    EVP_CipherInit_ex(ctx, EVP_aes_256_cbc(), NULL, (const unsigned char *)key, NULL, 1);

    // Encrypt the plaintext
    int len = strlen(plaintext);
    EVP_EncryptUpdate(ctx, (unsigned char *)ciphertext, &len, (const unsigned char *)plaintext, len);
    EVP_EncryptFinal_ex(ctx, (unsigned char *)ciphertext + len, &len);

    // Clean up
    EVP_CIPHER_CTX_free(ctx);
}

// Function to decrypt a string using AES-256-CBC
void decrypt_string(const char *ciphertext, char *plaintext, const char *key) {
    // Create an AES-256-CBC context
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    EVP_CipherInit_ex(ctx, EVP_aes_256_cbc(), NULL, (const unsigned char *)key, NULL, 0);

    // Decrypt the ciphertext
    int len = strlen(ciphertext);
    EVP_DecryptUpdate(ctx, (unsigned char *)plaintext, &len, (const unsigned char *)ciphertext, len);
    EVP_DecryptFinal_ex(ctx, (unsigned char *)plaintext + len, &len);

    // Clean up
    EVP_CIPHER_CTX_free(ctx);
}

int main(void) {
    // Key for encryption and decryption
    const char *key = "This is a secret key";

    // Plaintext to encrypt
    const char *plaintext = "Hello, world!";

    // Ciphertext to decrypt
    char ciphertext[BUF_SIZE];

    // Encrypt the plaintext
    encrypt_string(plaintext, ciphertext, key);

    // Decrypt the ciphertext
    char decrypted[BUF_SIZE];
    decrypt_string(ciphertext, decrypted, key);

    // Print the decrypted plaintext
    printf("Decrypted plaintext: %s\n", decrypted);

    return 0;
}