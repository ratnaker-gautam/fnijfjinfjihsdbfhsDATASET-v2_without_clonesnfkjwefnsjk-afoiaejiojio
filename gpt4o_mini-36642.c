//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

// Function to compute the SHA-256 hash of a given input
void compute_sha256(const char *input, unsigned char output[SHA256_DIGEST_LENGTH]) {
    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, input, strlen(input));
    SHA256_Final(output, &sha256);
}

// Function to convert binary hash to a hexadecimal string
void to_hex_string(const unsigned char *hash, char *output) {
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        sprintf(output + (i * 2), "%02x", hash[i]);
    }
    output[SHA256_DIGEST_LENGTH * 2] = '\0'; // Null-terminate the string
}

int main() {
    // User input
    char input[256];
    printf("Enter a string to hash: ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from the input, if present
    size_t len = strlen(input);
    if (len > 0 && input[len-1] == '\n') {
        input[len-1] = '\0';
    }

    unsigned char hash[SHA256_DIGEST_LENGTH];
    
    // Compute the hash
    compute_sha256(input, hash);
    
    // Prepare to convert binary hash to hex
    char hex_output[SHA256_DIGEST_LENGTH * 2 + 1];
    to_hex_string(hash, hex_output);
    
    // Output the result
    printf("SHA-256 hash of '%s': %s\n", input, hex_output);
    
    // Create a simple menu for continuous hashing
    char choice;
    while (1) {
        printf("Do you want to hash another string? (y/n): ");
        choice = getchar();
        getchar(); // to consume the newline character
        if (choice == 'n' || choice == 'N') {
            break;
        } else if (choice == 'y' || choice == 'Y') {
            printf("Enter a string to hash: ");
            fgets(input, sizeof(input), stdin);
            len = strlen(input);
            if (len > 0 && input[len-1] == '\n') {
                input[len-1] = '\0';
            }
            compute_sha256(input, hash);
            to_hex_string(hash, hex_output);
            printf("SHA-256 hash of '%s': %s\n", input, hex_output);
        } else {
            printf("Invalid choice. Please enter 'y' or 'n'.\n");
        }
    }
    
    printf("Goodbye!\n");
    return 0;
}