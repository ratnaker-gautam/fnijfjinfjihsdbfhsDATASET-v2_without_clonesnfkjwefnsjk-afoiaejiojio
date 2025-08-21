//Code Llama-13B DATASET v1.0 Category: Cryptography Implementation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <openssl/aes.h>
#include <openssl/evp.h>

#define KEY_LENGTH 32
#define IV_LENGTH 16
#define TAG_LENGTH 16

void encrypt(unsigned char* plaintext, int plaintext_len, unsigned char* key, unsigned char* iv, unsigned char* ciphertext, unsigned char* tag) {
    EVP_CIPHER_CTX* ctx;
    int len;

    ctx = EVP_CIPHER_CTX_new();
    EVP_EncryptInit_ex(ctx, EVP_aes_256_gcm(), NULL, NULL, NULL);
    EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, IV_LENGTH, NULL);
    EVP_EncryptInit_ex(ctx, NULL, NULL, key, iv);
    EVP_EncryptUpdate(ctx, ciphertext, &len, plaintext, plaintext_len);
    EVP_EncryptFinal_ex(ctx, ciphertext + len, &len);
    EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, TAG_LENGTH, tag);
    EVP_CIPHER_CTX_free(ctx);
}

void decrypt(unsigned char* ciphertext, int ciphertext_len, unsigned char* key, unsigned char* iv, unsigned char* tag, unsigned char* plaintext) {
    EVP_CIPHER_CTX* ctx;
    int len;

    ctx = EVP_CIPHER_CTX_new();
    EVP_DecryptInit_ex(ctx, EVP_aes_256_gcm(), NULL, NULL, NULL);
    EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, IV_LENGTH, NULL);
    EVP_DecryptInit_ex(ctx, NULL, NULL, key, iv);
    EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG, TAG_LENGTH, tag);
    EVP_DecryptUpdate(ctx, plaintext, &len, ciphertext, ciphertext_len);
    EVP_DecryptFinal_ex(ctx, plaintext + len, &len);
    EVP_CIPHER_CTX_free(ctx);
}

int main(int argc, char* argv[]) {
    unsigned char key[] = "0123456789abcdef0123456789abcdef";
    unsigned char iv[] = "0123456789abcdef";
    unsigned char plaintext[] = "This is a plaintext message";
    unsigned char ciphertext[strlen(plaintext) + TAG_LENGTH];
    unsigned char tag[TAG_LENGTH];
    unsigned char decrypted[strlen(plaintext)];

    encrypt(plaintext, strlen(plaintext), key, iv, ciphertext, tag);
    decrypt(ciphertext, strlen(plaintext), key, iv, tag, decrypted);

    printf("Ciphertext: ");
    for (int i = 0; i < strlen(plaintext) + TAG_LENGTH; i++) {
        printf("%02x", ciphertext[i]);
    }
    printf("\n");

    printf("Tag: ");
    for (int i = 0; i < TAG_LENGTH; i++) {
        printf("%02x", tag[i]);
    }
    printf("\n");

    printf("Decrypted: %s\n", decrypted);

    return 0;
}