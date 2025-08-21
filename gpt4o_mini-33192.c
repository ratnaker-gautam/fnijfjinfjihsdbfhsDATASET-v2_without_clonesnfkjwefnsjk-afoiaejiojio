//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define AES_KEY_LENGTH 256
#define AES_BLOCK_SIZE 16

void handleErrors() {
    fprintf(stderr, "An error occurred\n");
    exit(EXIT_FAILURE);
}

void encrypt(const unsigned char *input, unsigned char *output, const unsigned char *key) {
    AES_KEY encryptKey;
    if (AES_set_encrypt_key(key, AES_KEY_LENGTH, &encryptKey) < 0) {
        handleErrors();
    }

    AES_encrypt(input, output, &encryptKey);
}

void decrypt(const unsigned char *input, unsigned char *output, const unsigned char *key) {
    AES_KEY decryptKey;
    if (AES_set_decrypt_key(key, AES_KEY_LENGTH, &decryptKey) < 0) {
        handleErrors();
    }

    AES_decrypt(input, output, &decryptKey);
}

void generate_key(unsigned char *key) {
    if (!RAND_bytes(key, AES_KEY_LENGTH / 8)) {
        handleErrors();
    }
}

void print_hex(const unsigned char *data, size_t length) {
    for (size_t i = 0; i < length; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}

int main() {
    unsigned char key[AES_KEY_LENGTH / 8]; // AES Key
    unsigned char input[AES_BLOCK_SIZE];    // Input block
    unsigned char encrypted[AES_BLOCK_SIZE]; // Encrypted block
    unsigned char decrypted[AES_BLOCK_SIZE]; // Decrypted block

    // Generate a random AES key
    generate_key(key);
    printf("Generated AES Key: ");
    print_hex(key, sizeof(key));

    // Input example
    strcpy((char *)input, "Hello, World!!!");  // Input not longer than AES_BLOCK_SIZE
    printf("Original Input: %s\n", input);

    // Encrypt
    encrypt(input, encrypted, key);
    printf("Encrypted Output: ");
    print_hex(encrypted, sizeof(encrypted));

    // Decrypt
    decrypt(encrypted, decrypted, key);
    printf("Decrypted Output: %s\n", decrypted);

    return 0;
}