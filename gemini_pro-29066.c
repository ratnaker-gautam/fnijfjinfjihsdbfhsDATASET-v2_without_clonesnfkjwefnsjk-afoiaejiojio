//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>

// Define the key and IV for AES encryption
unsigned char key[] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
unsigned char iv[] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

// Function to encrypt data using AES encryption
int encrypt_aes(unsigned char *plaintext, int plaintext_len, unsigned char *ciphertext)
{
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    if (!ctx)
    {
        fprintf(stderr, "Error: EVP_CIPHER_CTX_new() failed\n");
        return -1;
    }

    if (!EVP_CipherInit_ex(ctx, EVP_aes_128_cbc(), NULL, key, iv, 1 /* encrypt */))
    {
        fprintf(stderr, "Error: EVP_CipherInit_ex() failed\n");
        EVP_CIPHER_CTX_free(ctx);
        return -1;
    }

    int ciphertext_len = 0;
    if (!EVP_CipherUpdate(ctx, ciphertext, &ciphertext_len, plaintext, plaintext_len))
    {
        fprintf(stderr, "Error: EVP_CipherUpdate() failed\n");
        EVP_CIPHER_CTX_free(ctx);
        return -1;
    }

    int final_len = 0;
    if (!EVP_CipherFinal_ex(ctx, ciphertext + ciphertext_len, &final_len))
    {
        fprintf(stderr, "Error: EVP_CipherFinal_ex() failed\n");
        EVP_CIPHER_CTX_free(ctx);
        return -1;
    }

    ciphertext_len += final_len;
    EVP_CIPHER_CTX_free(ctx);
    return ciphertext_len;
}

// Function to decrypt data using AES decryption
int decrypt_aes(unsigned char *ciphertext, int ciphertext_len, unsigned char *plaintext)
{
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    if (!ctx)
    {
        fprintf(stderr, "Error: EVP_CIPHER_CTX_new() failed\n");
        return -1;
    }

    if (!EVP_CipherInit_ex(ctx, EVP_aes_128_cbc(), NULL, key, iv, 0 /* decrypt */))
    {
        fprintf(stderr, "Error: EVP_CipherInit_ex() failed\n");
        EVP_CIPHER_CTX_free(ctx);
        return -1;
    }

    int plaintext_len = 0;
    if (!EVP_CipherUpdate(ctx, plaintext, &plaintext_len, ciphertext, ciphertext_len))
    {
        fprintf(stderr, "Error: EVP_CipherUpdate() failed\n");
        EVP_CIPHER_CTX_free(ctx);
        return -1;
    }

    int final_len = 0;
    if (!EVP_CipherFinal_ex(ctx, plaintext + plaintext_len, &final_len))
    {
        fprintf(stderr, "Error: EVP_CipherFinal_ex() failed\n");
        EVP_CIPHER_CTX_free(ctx);
        return -1;
    }

    plaintext_len += final_len;
    EVP_CIPHER_CTX_free(ctx);
    return plaintext_len;
}

int main()
{
    // Define the plaintext and ciphertext buffers
    unsigned char plaintext[] = "Hello, world!";
    int plaintext_len = strlen(plaintext);
    unsigned char ciphertext[1024] = {0};
    int ciphertext_len = 0;

    // Encrypt the plaintext using AES encryption
    ciphertext_len = encrypt_aes(plaintext, plaintext_len, ciphertext);
    if (ciphertext_len == -1)
    {
        fprintf(stderr, "Error: encrypt_aes() failed\n");
        return EXIT_FAILURE;
    }

    // Print the ciphertext
    printf("Ciphertext: %s\n", ciphertext);

    // Decrypt the ciphertext using AES decryption
    unsigned char decrypted_plaintext[1024] = {0};
    int decrypted_plaintext_len = 0;
    decrypted_plaintext_len = decrypt_aes(ciphertext, ciphertext_len, decrypted_plaintext);
    if (decrypted_plaintext_len == -1)
    {
        fprintf(stderr, "Error: decrypt_aes() failed\n");
        return EXIT_FAILURE;
    }

    // Print the decrypted plaintext
    printf("Decrypted plaintext: %s\n", decrypted_plaintext);

    return EXIT_SUCCESS;
}