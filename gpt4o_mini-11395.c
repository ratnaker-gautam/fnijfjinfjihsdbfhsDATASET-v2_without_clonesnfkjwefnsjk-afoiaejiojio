//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <openssl/sha.h>

#define SHA256_HEX_LENGTH (SHA256_DIGEST_LENGTH * 2 + 1)

// Function to convert the hash to a hex string
void hash_to_hex(unsigned char* hash, char* outputBuffer) {
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        sprintf(&(outputBuffer[i * 2]), "%02x", hash[i]);
    }
}

// Function to compute the SHA-256 hash of a given input string
void compute_sha256(const char* inputString) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    
    // Compute SHA-256, result is stored in 'hash'
    SHA256((unsigned char*)inputString, strlen(inputString), hash);
    
    // Prepare the output buffer
    char hashString[SHA256_HEX_LENGTH];
    hashString[0] = '\0'; // Initialize to empty string

    // Convert the hash to a hex string
    hash_to_hex(hash, hashString);
    
    // Display the result
    printf("Input: %s\n", inputString);
    printf("SHA-256 Hash: %s\n", hashString);
}

int main() {
    char inputString[256]; // Buffer to store user input

    while (1) {
        printf("Enter a string to hash (or type 'exit' to quit): ");
        fgets(inputString, sizeof(inputString), stdin);
        
        // Remove newline character from input
        inputString[strcspn(inputString, "\n")] = 0;

        // Check if user wants to exit
        if (strcmp(inputString, "exit") == 0) {
            printf("Exiting the hash program. Goodbye!\n");
            break;
        }

        // Compute and display the SHA-256 hash
        compute_sha256(inputString);
    }

    return 0;
}