//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <openssl/evp.h>

void encrypt(unsigned char *plaintext, int plaintext_len, unsigned char *key,
            unsigned char *iv, unsigned char *ciphertext)
{
    EVP_CIPHER_CTX *ctx;
    int len;

    /* Create and initialise the context */
    if (!(ctx = EVP_CIPHER_CTX_new()))
    {
        printf("EVP_CIPHER_CTX_new() failed\n");
        exit(1);
    }

    /* Initialise the encryption operation. IMPORTANT - ensure you use a key
     * and IV size appropriate for your cipher
     * In this example we are using 256 bit AES (32 byte key) and a
     * 16 byte IV */
    if (1 != EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv))
    {
        printf("EVP_EncryptInit_ex() failed\n");
        EVP_CIPHER_CTX_free(ctx);
        exit(1);
    }

    /* Provide the message to be encrypted, and obtain the encrypted output.
     * EVP_EncryptUpdate can be called multiple times if necessary
     */
    if (1 != EVP_EncryptUpdate(ctx, ciphertext, &len, plaintext, plaintext_len))
    {
        printf("EVP_EncryptUpdate() failed\n");
        EVP_CIPHER_CTX_free(ctx);
        exit(1);
    }

    /* Finalise the encryption. Further ciphertext bytes may be written at
     * this stage.
     */
    if (1 != EVP_EncryptFinal_ex(ctx, ciphertext + len, &len))
    {
        printf("EVP_EncryptFinal_ex() failed\n");
        EVP_CIPHER_CTX_free(ctx);
        exit(1);
    }

    /* Clean up */
    EVP_CIPHER_CTX_free(ctx);
}

void decrypt(unsigned char *ciphertext, int ciphertext_len, unsigned char *key,
            unsigned char *iv, unsigned char *plaintext)
{
    EVP_CIPHER_CTX *ctx;
    int len;

    /* Create and initialise the context */
    if (!(ctx = EVP_CIPHER_CTX_new()))
    {
        printf("EVP_CIPHER_CTX_new() failed\n");
        exit(1);
    }

    /* Initialise the decryption operation. IMPORTANT - ensure you use a key
     * and IV size appropriate for your cipher
     * In this example we are using 256 bit AES (32 byte key) and a
     * 16 byte IV */
    if (1 != EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv))
    {
        printf("EVP_DecryptInit_ex() failed\n");
        EVP_CIPHER_CTX_free(ctx);
        exit(1);
    }

    /* Provide the message to be decrypted, and obtain the decrypted output.
     * EVP_DecryptUpdate can be called multiple times if necessary
     */
    if (1 != EVP_DecryptUpdate(ctx, plaintext, &len, ciphertext, ciphertext_len))
    {
        printf("EVP_DecryptUpdate() failed\n");
        EVP_CIPHER_CTX_free(ctx);
        exit(1);
    }

    /* Finalise the decryption. Further plaintext bytes may be written at
     * this stage.
     */
    if (1 != EVP_DecryptFinal_ex(ctx, plaintext + len, &len))
    {
        printf("EVP_DecryptFinal_ex() failed\n");
        EVP_CIPHER_CTX_free(ctx);
        exit(1);
    }

    /* Clean up */
    EVP_CIPHER_CTX_free(ctx);
}

int main(int argc, char const *argv[])
{
    unsigned char *plaintext = "Hello, world!";
    unsigned char *key = "0123456789abcdef0123456789abcdef";
    unsigned char *iv = "0123456789abcdef";
    unsigned char ciphertext[1024];
    unsigned char decryptedtext[1024];

    encrypt(plaintext, strlen(plaintext), key, iv, ciphertext);
    decrypt(ciphertext, strlen(ciphertext), key, iv, decryptedtext);

    printf("Plaintext: %s\n", plaintext);
    printf("Ciphertext: %s\n", ciphertext);
    printf("Decrypted text: %s\n", decryptedtext);

    return 0;
}