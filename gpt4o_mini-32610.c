//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

// Function to compute SHA-256 hash
void compute_sha256(const char *input, unsigned char output[SHA256_DIGEST_LENGTH]) {
    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, input, strlen(input));
    SHA256_Final(output, &sha256);
}

// Function to convert byte array to hexadecimal string
void bytes_to_hex(const unsigned char *bytes, char *output, size_t length) {
    for (size_t i = 0; i < length; i++) {
        sprintf(output + (i * 2), "%02x", bytes[i]);
    }
    output[length * 2] = '\0'; // Null-terminate the string
}

// Function to display the hash in a readable format
void display_hash(const unsigned char hash[SHA256_DIGEST_LENGTH]) {
    char hash_hex[SHA256_DIGEST_LENGTH * 2 + 1];
    bytes_to_hex(hash, hash_hex, SHA256_DIGEST_LENGTH);
    printf("SHA-256 Hash: %s\n", hash_hex);
}

// Main program
int main() {
    char input[1024];
    unsigned char hash[SHA256_DIGEST_LENGTH];

    printf("Enter a string to hash: ");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the newline character from the end if present
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        // Compute the SHA-256 hash
        compute_sha256(input, hash);

        // Display the computed hash
        display_hash(hash);
    } else {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}