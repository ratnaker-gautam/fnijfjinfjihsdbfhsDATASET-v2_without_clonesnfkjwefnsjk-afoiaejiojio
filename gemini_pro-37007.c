//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>
#include <openssl/err.h>

void handle_errors(void)
{
    ERR_print_errors_fp(stderr);
    abort();
}

int encrypt(unsigned char *plaintext, int plaintext_len, unsigned char *key,
            unsigned char *iv, unsigned char *ciphertext)
{
    EVP_CIPHER_CTX *ctx;
    int ciphertext_len;

    if (!(ctx = EVP_CIPHER_CTX_new()))
        handle_errors();

    if (1 != EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv))
        handle_errors();

    if (1 != EVP_EncryptUpdate(ctx, ciphertext, &ciphertext_len, plaintext, plaintext_len))
        handle_errors();

    if (1 != EVP_EncryptFinal_ex(ctx, ciphertext + ciphertext_len, &ciphertext_len))
        handle_errors();

    EVP_CIPHER_CTX_free(ctx);

    return ciphertext_len;
}

int decrypt(unsigned char *ciphertext, int ciphertext_len, unsigned char *key,
            unsigned char *iv, unsigned char *plaintext)
{
    EVP_CIPHER_CTX *ctx;
    int plaintext_len;

    if (!(ctx = EVP_CIPHER_CTX_new()))
        handle_errors();

    if (1 != EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv))
        handle_errors();

    if (1 != EVP_DecryptUpdate(ctx, plaintext, &plaintext_len, ciphertext, ciphertext_len))
        handle_errors();

    if (1 != EVP_DecryptFinal_ex(ctx, plaintext + plaintext_len, &plaintext_len))
        handle_errors();

    EVP_CIPHER_CTX_free(ctx);

    return plaintext_len;
}

int main(void)
{
    unsigned char plaintext[] = "The quick brown fox jumps over the lazy dog";
    unsigned char key[] = "0123456789abcdef0123456789abcdef";
    unsigned char iv[] = "0123456789abcdef";
    unsigned char ciphertext[1024];
    int ciphertext_len;

    ciphertext_len = encrypt(plaintext, strlen(plaintext), key, iv, ciphertext);

    printf("Ciphertext: %s\n", ciphertext);

    unsigned char decryptedtext[1024];
    int decryptedtext_len;

    decryptedtext_len = decrypt(ciphertext, ciphertext_len, key, iv, decryptedtext);

    printf("Decryptedtext: %s\n", decryptedtext);

    return 0;
}