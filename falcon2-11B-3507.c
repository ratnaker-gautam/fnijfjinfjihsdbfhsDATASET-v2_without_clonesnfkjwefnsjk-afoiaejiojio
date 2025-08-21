//Falcon2-11B DATASET v1.0 Category: Cryptography Implementation ; Style: single-threaded
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <openssl/evp.h>

// Function to encrypt a message
void encrypt(unsigned char *message, unsigned int len, unsigned char *key, unsigned char *iv) {
    EVP_CIPHER_CTX *ctx;
    int len_encrypted;

    ctx = EVP_CIPHER_CTX_new();
    EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv);
    EVP_EncryptUpdate(ctx, message, &len_encrypted, message, len);
    EVP_EncryptFinal_ex(ctx, message + len_encrypted, &len_encrypted);
    EVP_CIPHER_CTX_free(ctx);
}

// Function to decrypt a message
void decrypt(unsigned char *ciphertext, unsigned int len, unsigned char *key, unsigned char *iv) {
    EVP_CIPHER_CTX *ctx;
    int len_decrypted;

    ctx = EVP_CIPHER_CTX_new();
    EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv);
    EVP_DecryptUpdate(ctx, ciphertext, &len_decrypted, ciphertext, len);
    EVP_DecryptFinal_ex(ctx, ciphertext + len_decrypted, &len_decrypted);
    EVP_CIPHER_CTX_free(ctx);
}

int main(int argc, char *argv[]) {
    unsigned char message[] = "This is a secret message";
    unsigned char key[] = "secretkey";
    unsigned char iv[] = "initializationvector";
    unsigned char ciphertext[sizeof(message)];
    unsigned char decrypted[sizeof(message)];

    // Encrypt the message
    encrypt(message, sizeof(message), key, iv);

    // Decrypt the ciphertext
    decrypt(ciphertext, sizeof(ciphertext), key, iv);

    // Print the encrypted and decrypted messages
    printf("Encrypted message: ");
    for (int i = 0; i < sizeof(message); i++) {
        printf("%02x", ciphertext[i]);
    }
    printf("\nDecrypted message: ");
    for (int i = 0; i < sizeof(message); i++) {
        printf("%02x", decrypted[i]);
    }

    return 0;
}