//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

#define BLOCK_SIZE 16
#define KEY_SIZE 32
#define MAX_LENGTH 1024

void generateRandomKey(uint8_t key[KEY_SIZE]) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256; // Generate random byte
    }
}

void xorOperation(uint8_t *data, const uint8_t *key, size_t length) {
    for (size_t i = 0; i < length; i++) {
        data[i] ^= key[i % KEY_SIZE]; // XOR each byte with the key
    }
}

void encryptData(const char *input, uint8_t *encrypted, const uint8_t key[KEY_SIZE]) {
    size_t length = strlen(input);
    size_t paddedLength = length + (BLOCK_SIZE - (length % BLOCK_SIZE)) % BLOCK_SIZE;

    memcpy(encrypted, input, length);
    memset(encrypted + length, 0, paddedLength - length); // Padding with zeros

    xorOperation(encrypted, key, paddedLength); // Encrypt with XOR
}

void decryptData(const uint8_t *encrypted, char *output, const uint8_t key[KEY_SIZE], size_t origLength) {
    size_t paddedLength = origLength + (BLOCK_SIZE - (origLength % BLOCK_SIZE)) % BLOCK_SIZE;

    memcpy(output, encrypted, paddedLength); // Copy encrypted data
    xorOperation(output, key, paddedLength); // Decrypt with XOR
    output[origLength] = '\0'; // Null-terminate the string
}

void printHex(const uint8_t *data, size_t length) {
    for (size_t i = 0; i < length; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL)); // Seed for random key generation

    char input[MAX_LENGTH];
    uint8_t key[KEY_SIZE];
    uint8_t encrypted[MAX_LENGTH];
    char decrypted[MAX_LENGTH];

    // Input data
    printf("Enter the text to encrypt: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character

    // Generate key
    generateRandomKey(key);
    
    // Encrypt
    encryptData(input, encrypted, key);

    // Output encrypted data
    printf("Encrypted data (hex): ");
    printHex(encrypted, (strlen(input) + (BLOCK_SIZE - (strlen(input) % BLOCK_SIZE)) % BLOCK_SIZE));

    // Decrypt
    decryptData(encrypted, decrypted, key, strlen(input));

    // Output decrypted data
    printf("Decrypted text: %s\n", decrypted);

    return 0;
}