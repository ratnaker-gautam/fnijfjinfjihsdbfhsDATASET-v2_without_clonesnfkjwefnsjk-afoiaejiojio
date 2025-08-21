//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define AES_BLOCK_SIZE 16 // AES operates on 128-bit blocks
#define MAX_TEXT_LENGTH 1024

void handleErrors() {
    fprintf(stderr, "An error occurred!\n");
    exit(EXIT_FAILURE);
}

void printHex(const unsigned char *data, int length) {
    for (int i = 0; i < length; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}

void generateRandomIV(unsigned char *iv) {
    if (!RAND_bytes(iv, AES_BLOCK_SIZE)) {
        handleErrors();
    }
}

void aes_encrypt(const unsigned char *key, const unsigned char *input, unsigned char *output, unsigned char *iv) {
    AES_KEY encryptKey;
    if (AES_set_encrypt_key(key, 128, &encryptKey) < 0) {
        handleErrors();
    }

    // Initialize output with IV and encrypt input
    memcpy(output, iv, AES_BLOCK_SIZE);
    AES_cbc_encrypt(input, output + AES_BLOCK_SIZE, AES_BLOCK_SIZE, &encryptKey, output, AES_ENCRYPT);
}

void aes_decrypt(const unsigned char *key, const unsigned char *input, unsigned char *output) {
    AES_KEY decryptKey;
    
    if (AES_set_decrypt_key(key, 128, &decryptKey) < 0) {
        handleErrors();
    }
    
    // Decrypt and return
    AES_cbc_encrypt(input + AES_BLOCK_SIZE, output, AES_BLOCK_SIZE, &decryptKey, (unsigned char *)input, AES_DECRYPT);
}

int main() {
    unsigned char key[AES_BLOCK_SIZE] = "thisisaverybad"; // 128-bit key
    unsigned char iv[AES_BLOCK_SIZE];
    unsigned char encrypted[MAX_TEXT_LENGTH + AES_BLOCK_SIZE];
    unsigned char decrypted[MAX_TEXT_LENGTH + 1];

    // Sample text to encrypt
    const char *text = "Hello, modern encryption in C!";
    unsigned char input[AES_BLOCK_SIZE + 1];
    memset(input, 0, AES_BLOCK_SIZE + 1);
    
    // Pad the input data
    size_t inputLength = strlen(text);
    if (inputLength > AES_BLOCK_SIZE) {
        fprintf(stderr, "Input text too long!\n");
        return 1;
    }
    memcpy(input, text, inputLength);

    // Generate a random IV
    generateRandomIV(iv);

    // Encrypt the data
    aes_encrypt(key, input, encrypted, iv);
    
    // Print the encrypted data
    printf("Encrypted Output (Hex):\n");
    printHex(encrypted, AES_BLOCK_SIZE + AES_BLOCK_SIZE);

    // Decrypt the data
    aes_decrypt(key, encrypted, decrypted);
    decrypted[AES_BLOCK_SIZE] = '\0'; // Null terminate the string

    // Print the decrypted data
    printf("Decrypted Output:\n%s\n", decrypted);

    return 0;
}