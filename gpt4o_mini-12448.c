//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: secure
#include <stdio.h>
#include <string.h>
#include <openssl/sha.h>

#define HASH_LENGTH SHA256_DIGEST_LENGTH
#define INPUT_SIZE 1024

// Function to compute the SHA-256 hash of a given input
void compute_sha256(const unsigned char* input, size_t length, unsigned char output[HASH_LENGTH]) {
    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, input, length);
    SHA256_Final(output, &sha256);
}

// Function to print the hash in a readable hex format
void print_hash(unsigned char output[HASH_LENGTH]) {
    for (int i = 0; i < HASH_LENGTH; i++) {
        printf("%02x", output[i]);
    }
    printf("\n");
}

// Function to read input from the user
void read_input(char* input, size_t size) {
    printf("Enter the input string (max %zu characters): ", size - 1);
    if (fgets(input, size, stdin) == NULL) {
        perror("Error reading input");
        return;
    }

    // Remove the newline character if it was read
    size_t length = strlen(input);
    if (length > 0 && input[length - 1] == '\n') {
        input[length - 1] = '\0';
    }
}

// Main function
int main() {
    char input[INPUT_SIZE];
    unsigned char hash[HASH_LENGTH];

    // Read input from user
    read_input(input, sizeof(input));

    // Compute SHA-256 hash
    compute_sha256((unsigned char*)input, strlen(input), hash);

    // Print the resulting hash
    printf("SHA-256 Hash: ");
    print_hash(hash);

    return 0;
}