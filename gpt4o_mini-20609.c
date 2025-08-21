//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16     // Size of the key for encryption
#define BLOCK_SIZE 16   // Size of each block for our cipher
#define MAX_TEXT_SIZE 1024

// Function prototypes
void generate_key(unsigned char *key);
void encrypt(unsigned char *text, unsigned char *key);
void decrypt(unsigned char *text, unsigned char *key);
void print_hex(const unsigned char *data, size_t length);

// XOR encryption function
void xor_operation(unsigned char *data, unsigned char *key) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        data[i] ^= key[i];
    }
}

// Generate a random key for encryption
void generate_key(unsigned char *key) {
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256; // Generate random bytes
    }
}

// Encrypt the input text
void encrypt(unsigned char *text, unsigned char *key) {
    size_t len = strlen((char *)text);
    // Make sure length is a multiple of BLOCK_SIZE by padding
    size_t padded_len = ((len + BLOCK_SIZE - 1) / BLOCK_SIZE) * BLOCK_SIZE;
    unsigned char padded_text[MAX_TEXT_SIZE] = {0};
    memcpy(padded_text, text, len);
    
    // Perform XOR encryption
    for (size_t i = 0; i < padded_len; i += BLOCK_SIZE) {
        xor_operation(&padded_text[i], key);
    }

    printf("Encrypted Text: ");
    print_hex(padded_text, padded_len);
}

// Decrypt the input text
void decrypt(unsigned char *text, unsigned char *key) {
    size_t len = strlen((char *)text);
    unsigned char decrypted_text[MAX_TEXT_SIZE];

    // Perform XOR decryption
    for (size_t i = 0; i < len; i += BLOCK_SIZE) {
        xor_operation(&text[i], key);
    }

    printf("Decrypted Text: %s\n", text);
}

// Print data in hexadecimal format
void print_hex(const unsigned char *data, size_t length) {
    for (size_t i = 0; i < length; i++) {
        printf("%02x ", data[i]);
    }
    printf("\n");
}

int main() {
    unsigned char key[KEY_SIZE];
    unsigned char text[MAX_TEXT_SIZE];

    // Prompt user for input text
    printf("Enter text to encrypt (max %d characters): ", MAX_TEXT_SIZE - 1);
    fgets((char *)text, MAX_TEXT_SIZE, stdin);
    text[strcspn((char *)text, "\n")] = '\0'; // Remove trailing newline

    // Generate encryption key
    generate_key(key);
    printf("Generated Key: ");
    print_hex(key, KEY_SIZE);

    // Encrypt the text
    encrypt(text, key);

    // Prepare the encrypted text for decryption
    unsigned char encrypted_text[MAX_TEXT_SIZE];
    size_t padded_len = ((strlen((char *)text) + BLOCK_SIZE - 1) / BLOCK_SIZE) * BLOCK_SIZE;
    memcpy(encrypted_text, text, padded_len);

    // Decrypt the text
    decrypt(encrypted_text, key);

    return 0;
}