//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Function to perform a simple cryptographic hash on input data
uint32_t simple_hash(const char *data, size_t length) {
    uint32_t hash = 5381; // Start with a prime number
    int c;

    // Process each character of the input data
    for (size_t i = 0; i < length; ++i) {
        c = data[i];
        hash = ((hash << 5) + hash) + c; // hash * 33 + c
    }
    return hash; // Return the computed hash
}

// Function to convert hash to a hexadecimal string
void hash_to_hex(uint32_t hash, char *output) {
    sprintf(output, "%08x", hash); // Format the output as hexadecimal
}

// Main function
int main() {
    char input[256]; // Input buffer
    char hex_output[9]; // Buffer to hold the hexadecimal hash output
    uint32_t hash_value; // Variable to store the hash value
  
    // Artistic intro to the program 
    printf("******************************************\n");
    printf("          🖤 Simple C Hash Function      \n");
    printf("******************************************\n");
    printf("Enter a string to hash (max 255 characters): ");

    // Read user input
    fgets(input, sizeof(input), stdin);

    // Remove newline character if present
    input[strcspn(input, "\n")] = 0;

    // Calculate the hash value
    hash_value = simple_hash(input, strlen(input));

    // Convert hash to hexadecimal
    hash_to_hex(hash_value, hex_output);

    // Display results
    printf("Input: %s\n", input);
    printf("Hash: %s\n", hex_output);
    printf("******************************************\n");
    return 0;
}