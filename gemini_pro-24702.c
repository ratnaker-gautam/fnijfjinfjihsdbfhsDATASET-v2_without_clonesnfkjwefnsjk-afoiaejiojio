//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>

// Custom Encryption Function
int encrypt(unsigned char *plaintext, int plaintext_len, unsigned char *key,
            unsigned char *iv, unsigned char *ciphertext) {
    EVP_CIPHER_CTX *ctx;
    int ciphertext_len;

    // Create and initialize the encryption context
    if (!(ctx = EVP_CIPHER_CTX_new())) {
        return -1;
    }

    // Initialize the encryption operation.
    if (1 != EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv)) {
        EVP_CIPHER_CTX_free(ctx);
        return -1;
    }

    // Provide the plaintext to be encrypted, and obtain the encrypted output.
    if (1 != EVP_EncryptUpdate(ctx, ciphertext, &ciphertext_len, plaintext, plaintext_len)) {
        EVP_CIPHER_CTX_free(ctx);
        return -1;
    }

    // Finalize the encryption process.
    if (1 != EVP_EncryptFinal_ex(ctx, ciphertext + ciphertext_len, &ciphertext_len)) {
        EVP_CIPHER_CTX_free(ctx);
        return -1;
    }

    // Clean up
    EVP_CIPHER_CTX_free(ctx);
    return ciphertext_len;
}

// Custom Decryption Function
int decrypt(unsigned char *ciphertext, int ciphertext_len, unsigned char *key,
            unsigned char *iv, unsigned char *plaintext) {
    EVP_CIPHER_CTX *ctx;
    int plaintext_len;

    // Create and initialize the decryption context
    if (!(ctx = EVP_CIPHER_CTX_new())) {
        return -1;
    }

    // Initialize the decryption operation.
    if (1 != EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv)) {
        EVP_CIPHER_CTX_free(ctx);
        return -1;
    }

    // Provide the ciphertext to be decrypted, and obtain the plaintext output.
    if (1 != EVP_DecryptUpdate(ctx, plaintext, &plaintext_len, ciphertext, ciphertext_len)) {
        EVP_CIPHER_CTX_free(ctx);
        return -1;
    }

    // Finalize the decryption process.
    if (1 != EVP_DecryptFinal_ex(ctx, plaintext + plaintext_len, &plaintext_len)) {
        EVP_CIPHER_CTX_free(ctx);
        return -1;
    }

    // Clean up
    EVP_CIPHER_CTX_free(ctx);
    return plaintext_len;
}

int main() {
    // Define the plaintext to be encrypted
    char *plaintext = "This is a secret message.";

    // Generate a random 256-bit key
    unsigned char key[32];
    RAND_bytes(key, sizeof(key));

    // Generate a random 128-bit initialization vector
    unsigned char iv[16];
    RAND_bytes(iv, sizeof(iv));

    // Encrypt the plaintext
    int ciphertext_len;
    unsigned char ciphertext[1024];
    ciphertext_len = encrypt(plaintext, strlen(plaintext), key, iv, ciphertext);
    if (ciphertext_len < 0) {
        fprintf(stderr, "Error encrypting plaintext.\n");
        return -1;
    }

    // Decrypt the ciphertext
    int plaintext_len;
    unsigned char plaintext2[1024];
    plaintext_len = decrypt(ciphertext, ciphertext_len, key, iv, plaintext2);
    if (plaintext_len < 0) {
        fprintf(stderr, "Error decrypting ciphertext.\n");
        return -1;
    }

    // Print the decrypted plaintext
    printf("Decrypted plaintext: %s\n", plaintext2);

    return 0;
}