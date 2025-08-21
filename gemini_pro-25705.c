//GEMINI-pro DATASET v1.0 Category: Cryptographic hash function ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

// Define the size of the input buffer.
#define BUFFER_SIZE 1024

// Define the size of the output hash.
#define HASH_SIZE 32

// Declare the main function.
int main(int argc, char *argv[]) {
    // Check that the user has provided an input file.
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the input file.
    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Create a buffer to hold the input data.
    char buffer[BUFFER_SIZE];

    // Create a SHA-256 context.
    SHA256_CTX ctx;
    SHA256_Init(&ctx);

    // Read the input data in chunks and update the SHA-256 context.
    while (fread(buffer, 1, BUFFER_SIZE, fp) > 0) {
        SHA256_Update(&ctx, buffer, BUFFER_SIZE);
    }

    // Finalize the SHA-256 context and get the hash.
    unsigned char hash[HASH_SIZE];
    SHA256_Final(hash, &ctx);

    // Print the hash to the console.
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");

    // Close the input file.
    fclose(fp);

    return EXIT_SUCCESS;
}