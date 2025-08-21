//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <openssl/sha.h>

#define SHA256_BLOCK_SIZE 32  // SHA256 outputs a 256-bit hash

// Function to convert bytes to hex
void bytes_to_hex(const uint8_t *input, size_t length, char *output) {
    for (size_t i = 0; i < length; i++) {
        sprintf(&output[i * 2], "%02x", input[i]);
    }
}

// Function to compute SHA256 hash
void compute_sha256(const char *input, char *output_hash) {
    uint8_t hash[SHA256_BLOCK_SIZE];
    SHA256_CTX sha256;

    if (SHA256_Init(&sha256) != 1) {
        fprintf(stderr, "SHA256_Init failed\n");
        exit(EXIT_FAILURE);
    }

    if (SHA256_Update(&sha256, input, strlen(input)) != 1) {
        fprintf(stderr, "SHA256_Update failed\n");
        exit(EXIT_FAILURE);
    }

    if (SHA256_Final(hash, &sha256) != 1) {
        fprintf(stderr, "SHA256_Final failed\n");
        exit(EXIT_FAILURE);
    }

    bytes_to_hex(hash, SHA256_BLOCK_SIZE, output_hash);
}

// Function to read a string from user input
void get_user_input(char *buffer, size_t size) {
    printf("Enter the string to be hashed (max %zu characters): ", size - 1);
    if (fgets(buffer, size, stdin) == NULL) {
        fprintf(stderr, "Error reading input\n");
        exit(EXIT_FAILURE);
    }
    buffer[strcspn(buffer, "\n")] = '\0'; // Remove newline character
}

int main() {
    char input[256];
    char output_hash[SHA256_BLOCK_SIZE * 2 + 1]; // Each byte is represented by 2 hex digits + null terminator

    // Step 1: Get user input
    get_user_input(input, sizeof(input));

    // Step 2: Compute the SHA-256 hash of the input
    compute_sha256(input, output_hash);

    // Step 3: Display the result
    printf("SHA-256 Hash: %s\n", output_hash);

    return 0;
}