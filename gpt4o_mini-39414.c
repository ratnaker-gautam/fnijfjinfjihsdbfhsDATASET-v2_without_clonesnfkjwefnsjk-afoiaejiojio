//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 32

// Function to calculate a simple hash based on character values and recursion
void recursive_hash(const char *input, int len, unsigned char *hash, int index) {
    if (index == len) {
        return; // Base case: end of string
    }

    // Accumulate hash values based on character values
    // This is a simple modular hash generation for demonstration.
    hash[index % HASH_SIZE] ^= (unsigned char)(input[index] + (len - index)); 

    // Recursive call for the next character in the input string
    recursive_hash(input, len, hash, index + 1);
}

// Helper function to convert the hash into a hexadecimal string
void hash_to_hex(const unsigned char *hash, char *output) {
    for (int i = 0; i < HASH_SIZE; i++) {
        sprintf(&output[i * 2], "%02x", hash[i]);
    }
    output[HASH_SIZE * 2] = '\0'; // Null-terminate the string
}

// Main function to demonstrate the recursive hash
int main() {
    char input[256];
    unsigned char hash[HASH_SIZE] = {0}; // Initialize the hash array to 0
    char hex_output[HASH_SIZE * 2 + 1]; // Buffer to hold hex output

    printf("Enter a string to hash: ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character if present
    input[strcspn(input, "\n")] = 0;

    // Calculate the length of the input string
    int len = strlen(input);
    
    // Compute hash recursively
    recursive_hash(input, len, hash, 0);

    // Convert hash to hex representation
    hash_to_hex(hash, hex_output);

    printf("Hash: %s\n", hex_output);

    return 0;
}