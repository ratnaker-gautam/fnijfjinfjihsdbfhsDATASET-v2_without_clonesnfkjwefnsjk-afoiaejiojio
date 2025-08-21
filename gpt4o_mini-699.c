//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

#define HASH_SIZE 32

// Simple DJB2 hash function
unsigned long hash(const char *str) {
    unsigned long hash = 5381;
    int c;

    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c; // hash * 33 + c
    }
    
    return hash;
}

// A more complex hash function combining hash and randomness
void secure_hash(const char *input, uint8_t *output) {
    // Simple static salt to add more uniqueness
    const uint8_t salt[] = {0x42, 0x13, 0x67, 0x89, 0x7A, 0x9C, 0xB8, 0xE2};

    // Compute hash from input
    unsigned long h = hash(input);
    
    // Combine with salt using XOR
    for (int i = 0; i < HASH_SIZE; i++) {
        output[i] = (h ^ salt[i % sizeof(salt)]) & 0xFF;
        // A little randomness for each hash
        output[i] ^= (rand() % 256);
    }
}

// Function to convert output to hexadecimal string
void to_hex_string(const uint8_t *hash, char *output) {
    for (int i = 0; i < HASH_SIZE; i++) {
        sprintf(&output[i * 2], "%02x", hash[i]);
    }
    output[HASH_SIZE * 2] = '\0'; // Null-terminate the string
}

int main() {
    srand(time(NULL));  // Seed for random number generation

    char input[256];
    printf("Enter a string to hash: ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from input (if present)
    input[strcspn(input, "\n")] = 0;

    // Output buffer for the hash
    uint8_t hash_output[HASH_SIZE];
    char hex_output[HASH_SIZE * 2 + 1];

    // Generate the hash
    secure_hash(input, hash_output);
    
    // Convert to a hexadecimal string
    to_hex_string(hash_output, hex_output);
    
    // Show the results
    printf("Input: %s\n", input);
    printf("Hash: %s\n", hex_output);

    return 0;
}