//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define AES_KEY_LENGTH 128 // AES Key Length
#define BLOCK_SIZE 16 // AES Block Size in Bytes

// Function to handle errors
void handleErrors() {
    ERR_print_errors_fp(stderr);
    abort();
}

// Function for encryption
void encrypt(unsigned char *input, unsigned char *output, unsigned char *key) {
    AES_KEY encryptKey;
    if (AES_set_encrypt_key(key, AES_KEY_LENGTH, &encryptKey) < 0) {
        handleErrors();
    }

    AES_encrypt(input, output, &encryptKey);
}

// Function for decryption
void decrypt(unsigned char *input, unsigned char *output, unsigned char *key) {
    AES_KEY decryptKey;
    if (AES_set_decrypt_key(key, AES_KEY_LENGTH, &decryptKey) < 0) {
        handleErrors();
    }

    AES_decrypt(input, output, &decryptKey);
}

// Function to generate a random key
void generateRandomKey(unsigned char *key) {
    if (!RAND_bytes(key, AES_KEY_LENGTH / 8)) {
        handleErrors();
    }
}

// Function to print hex values
void printHex(const char *label, unsigned char *data, size_t len) {
    printf("%s: ", label);
    for (size_t i = 0; i < len; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}

int main() {
    unsigned char key[AES_KEY_LENGTH / 8]; // AES key
    unsigned char input[BLOCK_SIZE]; // Input block
    unsigned char encrypted[BLOCK_SIZE]; // Encrypted block
    unsigned char decrypted[BLOCK_SIZE]; // Decrypted block

    // Generate random key
    generateRandomKey(key);
    
    // Due to AES block size, input must be 16 bytes
    printf("Enter a block of plaintext (16 characters): ");
    fgets((char *)input, BLOCK_SIZE, stdin);
    input[strcspn((char *)input, "\n")] = 0; // Remove newline

    if (strlen((char *)input) > BLOCK_SIZE) {
        printf("Input too long, please enter 16 characters or fewer.\n");
        return 1;
    }

    // Encryption
    encrypt(input, encrypted, key);
    printHex("Key", key, sizeof(key));
    printHex("Input", input, sizeof(input));
    printHex("Encrypted", encrypted, sizeof(encrypted));

    // Decryption
    decrypt(encrypted, decrypted, key);
    decrypted[BLOCK_SIZE - 1] = '\0'; // Null-terminate the decrypted string
    printf("Decrypted: %s\n", decrypted);

    return 0;
}