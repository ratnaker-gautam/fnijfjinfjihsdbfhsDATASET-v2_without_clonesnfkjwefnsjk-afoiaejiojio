//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Function to print the contents of the byte array in hex format
void print_hex(const uint8_t *data, size_t length) {
    for (size_t i = 0; i < length; i++) {
        printf("%02x ", data[i]);
    }
    printf("\n");
}

// Simple XOR encryption function
void xor_encrypt_decrypt(uint8_t *data, size_t length, uint8_t key) {
    for (size_t i = 0; i < length; i++) {
        data[i] ^= key; // XOR operation
    }
}

// Function to generate a valid key
uint8_t generate_key() {
    return rand() % 256; // Return a random byte as a key
}

// Function to demonstrate encryption and decryption
void demonstrate_encryption(const char *text) {
    size_t length = strlen(text);
    uint8_t *data = malloc(length);
    if (!data) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(1);
    }
    
    // Convert string to bytes
    for (size_t i = 0; i < length; i++) {
        data[i] = (uint8_t)text[i];
    }

    // Generate a key
    uint8_t key = generate_key();
    printf("Generated Key: %02x\n", key);

    // Show original data
    printf("Original data: ");
    print_hex(data, length);

    // Encrypt the data
    xor_encrypt_decrypt(data, length, key);
    printf("Encrypted data: ");
    print_hex(data, length);

    // Decrypt the data
    xor_encrypt_decrypt(data, length, key);
    printf("Decrypted data: ");
    print_hex(data, length);
    
    // Convert back to string and display
    printf("Decrypted string: ");
    for (size_t i = 0; i < length; i++) {
        putchar(data[i]);
    }
    printf("\n");

    // Clean up
    free(data);
}

int main() {
    const char *message = "Hello, Cryptography!";
    printf("Initial Message: %s\n", message);

    // Demonstrate the encryption and decryption
    demonstrate_encryption(message);
    
    return 0;
}