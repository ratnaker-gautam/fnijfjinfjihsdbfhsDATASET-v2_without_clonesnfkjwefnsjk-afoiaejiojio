//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

// Function to print the hash in hexadecimal format
void print_hash(unsigned char *hash) {
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

// Function to securely clear sensitive data from memory
void secure_zero_memory(void *v, size_t n) {
    volatile char *p = v;
    while (n--) *p++ = 0;
}

// Function to compute the SHA-256 hash of the input message
void compute_sha256(const char *input) {
    if (input == NULL) {
        fprintf(stderr, "Input cannot be NULL!\n");
        exit(EXIT_FAILURE);
    }

    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256((unsigned char *)input, strlen(input), hash);

    printf("SHA-256 hash of the input: ");
    print_hash(hash);
}

// Main function to demonstrate usage
int main() {
    char input[256];

    printf("Welcome to the Paranoid SHA-256 Hash Computation Tool!\n");
    printf("Please enter a string to hash (max 255 characters): ");
    
    // Input validation
    if (fgets(input, sizeof(input), stdin) == NULL) {
        fprintf(stderr, "Error reading input!\n");
        exit(EXIT_FAILURE);
    }

    // Remove newline character inserted by fgets
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0'; // Replace with null terminator
    }

    // Ensure input is not empty
    if (strlen(input) == 0) {
        fprintf(stderr, "Input cannot be empty!\n");
        exit(EXIT_FAILURE);
    }

    // Compute and print the hash
    compute_sha256(input);

    // Clear sensitive data
    secure_zero_memory(input, sizeof(input));

    printf("Sensitive data cleared from memory.\n");
    return 0;
}