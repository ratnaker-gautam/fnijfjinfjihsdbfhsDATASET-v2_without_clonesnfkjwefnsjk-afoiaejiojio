//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

// Function to calculate the SHA-256 hash of an input string
void calculate_sha256(const char *input, unsigned char output[SHA256_DIGEST_LENGTH]) {
    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, input, strlen(input));
    SHA256_Final(output, &sha256);
}

// Function to convert the byte array to a hexadecimal string
void bytes_to_hex_string(const unsigned char *bytes, size_t length, char *output) {
    for (size_t i = 0; i < length; i++) {
        sprintf(output + (i * 2), "%02x", bytes[i]);
    }
    output[length * 2] = '\0'; // Null-terminate the output string
}

int main() {
    char input[256];
    unsigned char hash[SHA256_DIGEST_LENGTH];
    char hash_string[SHA256_DIGEST_LENGTH * 2 + 1]; // +1 for null terminator

    // Get input from the user
    printf("Enter a string to hash (max 255 characters): ");
    if (fgets(input, sizeof(input), stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    // Remove the newline character from the end if present
    size_t input_length = strlen(input);
    if (input_length > 0 && input[input_length - 1] == '\n') {
        input[input_length - 1] = '\0';
    }

    // Calculate SHA-256 hash
    calculate_sha256(input, hash);
    
    // Convert hash to a hexadecimal string
    bytes_to_hex_string(hash, SHA256_DIGEST_LENGTH, hash_string);

    // Output the result
    printf("SHA-256 hash of '%s': %s\n", input, hash_string);

    return EXIT_SUCCESS;
}