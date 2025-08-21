//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

#define HASH_LENGTH SHA256_DIGEST_LENGTH

// Function to compute the SHA-256 hash of a given string
void compute_sha256(const char *str, unsigned char outputBuffer[HASH_LENGTH]) {
    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, str, strlen(str));
    SHA256_Final(outputBuffer, &sha256);
}

// Function to convert the raw hash to a hexadecimal string
void hash_to_hexa(unsigned char hash[HASH_LENGTH], char outputBuffer[HASH_LENGTH * 2 + 1]) {
    for (int i = 0; i < HASH_LENGTH; ++i) {
        sprintf(outputBuffer + (i * 2), "%02x", hash[i]);
    }
    outputBuffer[HASH_LENGTH * 2] = '\0'; // Null-terminate the string
}

int main() {
    char inputString[256];
    unsigned char hash[HASH_LENGTH];
    char hashHex[HASH_LENGTH * 2 + 1];

    printf("Welcome to SHA-256 Hash Generator!\n");
    printf("Please enter a string to hash (max 255 characters): ");
    
    // Get user input
    if (fgets(inputString, sizeof(inputString), stdin) != NULL) {
        // Remove newline character, if present
        inputString[strcspn(inputString, "\n")] = 0;

        // Compute the SHA-256 hash
        compute_sha256(inputString, hash);

        // Convert hash to hexadecimal format
        hash_to_hexa(hash, hashHex);

        // Print the result
        printf("SHA-256 Hash of '%s': %s\n", inputString, hashHex);
    } else {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}