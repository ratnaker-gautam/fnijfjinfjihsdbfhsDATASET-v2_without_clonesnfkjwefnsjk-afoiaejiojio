//MISTRAL-7B DATASET v1.0 Category: Cryptography Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define KEY_SIZE 16
#define IV_SIZE 16
#define PLAINTEXT_SIZE 100

int main() {
    char key[KEY_SIZE + 1];
    char iv[IV_SIZE + 1];
    char plaintext[PLAINTEXT_SIZE + 1];
    char ciphertext[PLAINTEXT_SIZE + 1];
    int len;

    // Generate random key and IV
    RAND_bytes(key, KEY_SIZE);
    RAND_bytes(iv, IV_SIZE);

    // Encrypt the plaintext
    EVP_CIPHER_CTX *ctx;
    int encrypt_ok = 0;

    ctx = EVP_CIPHER_CTX_new();
    EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv);

    strncpy(plaintext, "This is a secret message", PLAINTEXT_SIZE);
    len = strlen(plaintext);

    EVP_EncryptUpdate(ctx, ciphertext, &len, (unsigned char *)plaintext, len);

    if (len > 0) {
        EVP_EncryptFinal_ex(ctx, ciphertext + len, &len);
        encrypt_ok = 1;
    }

    EVP_CIPHER_CTX_free(ctx);

    if (!encrypt_ok) {
        printf("Error during encryption!\n");
        return 1;
    }

    printf("Encrypted message: ");
    fwrite(ciphertext, len, 1, stdout);
    printf("\n");

    // Decrypt the ciphertext
    EVP_CIPHER_CTX *decctx;
    int decrypt_ok = 0;

    decctx = EVP_CIPHER_CTX_new();
    EVP_DecryptInit_ex(decctx, EVP_aes_256_cbc(), NULL, key, iv);

    len = strlen((char *)ciphertext);

    EVP_DecryptUpdate(decctx, plaintext, &len, (unsigned char *)ciphertext, len);

    if (len > 0) {
        EVP_DecryptFinal_ex(decctx, plaintext + len, &len);
        decrypt_ok = 1;
    }

    EVP_CIPHER_CTX_free(decctx);

    if (!decrypt_ok) {
        printf("Error during decryption!\n");
        return 1;
    }

    printf("Decrypted message: %s\n", plaintext);

    return 0;
}