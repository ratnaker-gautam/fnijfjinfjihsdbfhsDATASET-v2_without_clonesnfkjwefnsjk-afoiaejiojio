//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <openssl/sha.h> // Include OpenSSL for SHA-256

#define SHA256_BLOCK_SIZE 32 // SHA256 outputs a 32 byte hash
#define MAX_INPUT_SIZE 1024

// Function to print the hash in hexadecimal format
void print_hash(unsigned char hash[SHA256_BLOCK_SIZE]) {
    for (int i = 0; i < SHA256_BLOCK_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

// Function to perform SHA-256 hashing
void compute_sha256(const char *input, unsigned char output[SHA256_BLOCK_SIZE]) {
    SHA256((unsigned char *)input, strlen(input), output);
}

// Helper function to get user input securely
void get_user_input(char *buffer, size_t size) {
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len-1] == '\n') {
            buffer[len-1] = '\0';  // Remove newline character
        }
    } else {
        fprintf(stderr, "Error reading input!\n");
        exit(EXIT_FAILURE);
    }
}

// Main function
int main() {
    char user_input[MAX_INPUT_SIZE];
    unsigned char hash[SHA256_BLOCK_SIZE];

    printf("Secure SHA-256 Hash Generator\n");
    printf("Enter some text to hash (max %d characters):\n", MAX_INPUT_SIZE - 1);

    get_user_input(user_input, sizeof(user_input));

    // Print the input for verification
    printf("You entered: %s\n", user_input);

    // Compute the hash
    compute_sha256(user_input, hash);
    
    // Output the hash
    printf("SHA-256 Hash: ");
    print_hash(hash);
    
    return 0;
}