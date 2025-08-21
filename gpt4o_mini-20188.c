//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: multivariable
#include <stdio.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define AES_KEY_LENGTH 128  // AES key length in bits
#define BLOCK_SIZE 16        // AES block size in bytes

void handleErrors() {
    fprintf(stderr, "An error occurred!\n");
    exit(EXIT_FAILURE);
}

void generateRandomBytes(unsigned char *buffer, int length) {
    if (RAND_bytes(buffer, length) != 1) {
        handleErrors();
    }
}

void aesEncrypt(const unsigned char *plainText, const unsigned char *key, unsigned char *cipherText, const unsigned char *iv) {
    AES_KEY encryptKey;
    if (AES_set_encrypt_key(key, AES_KEY_LENGTH, &encryptKey) < 0) {
        handleErrors();
    }
    AES_cbc_encrypt(plainText, cipherText, BLOCK_SIZE, &encryptKey, (unsigned char *)iv, AES_ENCRYPT);
}

void aesDecrypt(const unsigned char *cipherText, const unsigned char *key, unsigned char *plainText, const unsigned char *iv) {
    AES_KEY decryptKey;
    if (AES_set_decrypt_key(key, AES_KEY_LENGTH, &decryptKey) < 0) {
        handleErrors();
    }
    AES_cbc_encrypt(cipherText, plainText, BLOCK_SIZE, &decryptKey, (unsigned char *)iv, AES_DECRYPT);
}

void printHex(unsigned char *data, int length) {
    for (int i = 0; i < length; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}

int main() {
    unsigned char key[AES_KEY_LENGTH / 8];  // AES key
    unsigned char iv[BLOCK_SIZE];            // Initialization vector
    unsigned char plainText[BLOCK_SIZE];     // Plaintext buffer
    unsigned char cipherText[BLOCK_SIZE];    // Ciphertext buffer
    unsigned char decryptedText[BLOCK_SIZE]; // Decrypted text buffer

    // Example plaintext input, must be of BLOCK_SIZE bytes
    strncpy((char *)plainText, "Hello, World!!!", BLOCK_SIZE);
    
    // Generate a random AES key and IV
    generateRandomBytes(key, sizeof(key));
    generateRandomBytes(iv, sizeof(iv));

    printf("Original Plaintext: %s\n", plainText);
    
    // Encrypt the plaintext
    aesEncrypt(plainText, key, cipherText, iv);
    printf("Ciphertext (hex): ");
    printHex(cipherText, BLOCK_SIZE);

    // Decrypt the ciphertext
    aesDecrypt(cipherText, key, decryptedText, iv);
    decryptedText[BLOCK_SIZE-1] = '\0'; // Null terminate string for printing
    printf("Decrypted Plaintext: %s\n", decryptedText);

    return 0;
}