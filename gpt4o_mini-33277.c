//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

#define HASH_LENGTH 64 // SHA-256 produces a 256-bit hash -> 64 hex characters

// Function to calculate SHA-256 hash
void calculate_sha256(const char *input, unsigned char output[SHA256_DIGEST_LENGTH]) {
    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, input, strlen(input));
    SHA256_Final(output, &sha256);
}

// Function to convert hash to hexadecimal representation
void hash_to_hex(const unsigned char *hash, char *output) {
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        sprintf(output + (i * 2), "%02x", hash[i]);
    }
}

// Function to prompt input and process the hashing
void prompt_and_process_hashing() {
    char input[256];
    unsigned char hash[SHA256_DIGEST_LENGTH];
    char hash_hex[HASH_LENGTH + 1]; // Extra byte for NULL terminator

    // Prompt user for input
    printf("Enter a string to hash using SHA-256: ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character, if present
    input[strcspn(input, "\n")] = 0;

    // Calculate the hash
    calculate_sha256(input, hash);

    // Convert to hex string
    hash_to_hex(hash, hash_hex);
    hash_hex[HASH_LENGTH] = '\0'; // NULL terminate the hex string

    // Display the resulting hash
    printf("SHA-256 Hash: %s\n", hash_hex);
}

// Main function
int main() {
    printf("Welcome to the SHA-256 Hash Calculator!\n");
    printf("You can hash any input string you like.\n");
    
    int keep_running = 1;
    while (keep_running) {
        prompt_and_process_hashing();
        
        char choice[10];
        printf("Do you want to hash another string? (yes/no): ");
        fgets(choice, sizeof(choice), stdin);
        
        // Check user input for exit condition
        if (strncasecmp(choice, "yes", 3) != 0) {
            keep_running = 0;
            printf("Thank you for using the SHA-256 Hash Calculator. Goodbye!\n");
        }
    }

    return 0;
}