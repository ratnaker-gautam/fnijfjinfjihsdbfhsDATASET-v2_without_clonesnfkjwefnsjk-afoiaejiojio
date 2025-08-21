//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 64 // Size of the hash in bytes
#define PRIME_NUMBER 31 // A prime number to ensure better distribution

// Function to compute a simple hash of the input string
void simple_hash(const char *input, unsigned char hash[HASH_SIZE]) {
    size_t len = strlen(input);
    unsigned long hash_value = 0;
    
    for (size_t i = 0; i < len; i++) {
        hash_value = (hash_value * PRIME_NUMBER) + (unsigned char)input[i];
    }

    for (int i = 0; i < HASH_SIZE; i++) {
        hash[i] = (hash_value >> (i * 8)) & 0xFF;
    }
}

// Function to convert hash bytes to a hexadecimal string for display
void hash_to_hex(const unsigned char hash[HASH_SIZE], char output[HASH_SIZE * 2 + 1]) {
    for (int i = 0; i < HASH_SIZE; i++) {
        sprintf(output + (i * 2), "%02x", hash[i]);
    }
    output[HASH_SIZE * 2] = '\0'; // Null-terminate the string
}

// Main function
int main() {
    char input[256];
    unsigned char hash[HASH_SIZE];
    char hash_hex[HASH_SIZE * 2 + 1];

    printf("Welcome to the Simple Cryptographic Hash Function!\n");
    printf("Enter a string to hash: ");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character if present
        input[strcspn(input, "\n")] = 0;

        simple_hash(input, hash);
        hash_to_hex(hash, hash_hex);

        printf("Input: %s\n", input);
        printf("Hash: %s\n", hash_hex);
    } else {
        fprintf(stderr, "Error reading input.\n");
    }

    return 0;
}