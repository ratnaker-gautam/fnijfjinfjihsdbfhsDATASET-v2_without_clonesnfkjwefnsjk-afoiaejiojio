//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

void compute_sha256(const char *input, unsigned char output[SHA256_DIGEST_LENGTH]) {
    // Create a SHA256 context
    SHA256_CTX sha256;
    SHA256_Init(&sha256);

    // Update the context with the input data
    SHA256_Update(&sha256, input, strlen(input));

    // Finalize the SHA256 hash
    SHA256_Final(output, &sha256);
}

void print_hash(unsigned char hash[SHA256_DIGEST_LENGTH]) {
    // Print the hash in hexadecimal format
    printf("SHA256: ");
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

int main() {
    // Input buffer
    char input[256];

    printf("Enter a string to hash (up to 255 characters): ");
    // Read user input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the newline character at the end, if present
        input[strcspn(input, "\n")] = 0;  
    } else {
        fprintf(stderr, "Error reading input.\n");
        return 1;
    }

    // Prepare the output hash
    unsigned char hash[SHA256_DIGEST_LENGTH];

    // Compute the SHA256 hash of the input
    compute_sha256(input, hash);

    // Print the resulting hash
    print_hash(hash);

    return 0;
}