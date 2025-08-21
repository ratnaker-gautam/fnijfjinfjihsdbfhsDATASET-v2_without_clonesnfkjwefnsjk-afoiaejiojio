//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define KEY_SIZE 16   // AES requires key size of 16, 24 or 32 bytes for AES-128, AES-192, AES-256
#define BLOCK_SIZE 16 // AES block size is always 16 bytes

// Function prototypes
void generate_key(uint8_t *key);
void xor_block(const uint8_t *input, const uint8_t *key, uint8_t *output);
void encrypt(const uint8_t *plaintext, const uint8_t *key, uint8_t *ciphertext);
void decrypt(const uint8_t *ciphertext, const uint8_t *key, uint8_t *plaintext);
void display_hex(const uint8_t *data, size_t length);

int main() {
    uint8_t key[KEY_SIZE];
    generate_key(key);

    const char *message = "Hello, World! This is a secret message!";
    size_t message_length = strlen(message);
    
    // Pad the message if necessary
    size_t padded_length = (message_length / BLOCK_SIZE + 1) * BLOCK_SIZE;
    uint8_t *plaintext = (uint8_t *)malloc(padded_length);
    uint8_t *ciphertext = (uint8_t *)malloc(padded_length);
    uint8_t *decrypted_text = (uint8_t *)malloc(padded_length);
    if (!plaintext || !ciphertext || !decrypted_text) {
        fprintf(stderr, "Memory allocation error\n");
        return EXIT_FAILURE;
    }
    
    // Copy message to plaintext and pad with zeros
    memcpy(plaintext, message, message_length);
    memset(plaintext + message_length, 0, padded_length - message_length);
    
    // Encrypt the plaintext
    encrypt(plaintext, key, ciphertext);
    
    // Decrypt the ciphertext
    decrypt(ciphertext, key, decrypted_text);
    
    // Display results
    printf("Original Message: %s\n", message);
    printf("Key: ");
    display_hex(key, KEY_SIZE);
    printf("Ciphertext: ");
    display_hex(ciphertext, padded_length);
    printf("Decrypted Text: %s\n", decrypted_text);

    // Free the allocated memory
    free(plaintext);
    free(ciphertext);
    free(decrypted_text);

    return EXIT_SUCCESS;
}

void generate_key(uint8_t *key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256; // Generate a random key
    }
}

void xor_block(const uint8_t *input, const uint8_t *key, uint8_t *output) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        output[i] = input[i] ^ key[i];
    }
}

void encrypt(const uint8_t *plaintext, const uint8_t *key, uint8_t *ciphertext) {
    for (size_t i = 0; i < strlen((char *)plaintext); i += BLOCK_SIZE) {
        xor_block(plaintext + i, key, ciphertext + i);
    }
}

void decrypt(const uint8_t *ciphertext, const uint8_t *key, uint8_t *plaintext) {
    for (size_t i = 0; i < strlen((char *)ciphertext); i += BLOCK_SIZE) {
        xor_block(ciphertext + i, key, plaintext + i);
    }
}

void display_hex(const uint8_t *data, size_t length) {
    for (size_t i = 0; i < length; i++) {
        printf("%02x ", data[i]);
    }
    printf("\n");
}