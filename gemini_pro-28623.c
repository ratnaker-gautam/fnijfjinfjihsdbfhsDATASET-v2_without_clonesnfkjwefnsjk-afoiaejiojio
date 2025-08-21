//GEMINI-pro DATASET v1.0 Category: Cryptographic hash function ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

// Custom hash function using SHA-256
unsigned char* custom_hash(const unsigned char* data, size_t data_len) {
    // Allocate memory for the hash
    unsigned char* hash = malloc(SHA256_DIGEST_LENGTH);
    if (hash == NULL) {
        fprintf(stderr, "Failed to allocate memory for hash\n");
        return NULL;
    }

    // Calculate the hash using SHA-256
    SHA256_CTX ctx;
    if (!SHA256_Init(&ctx)) {
        fprintf(stderr, "Failed to initialize SHA-256 context\n");
        free(hash);
        return NULL;
    }

    if (!SHA256_Update(&ctx, data, data_len)) {
        fprintf(stderr, "Failed to update SHA-256 context\n");
        free(hash);
        return NULL;
    }

    if (!SHA256_Final(hash, &ctx)) {
        fprintf(stderr, "Failed to finalize SHA-256 context\n");
        free(hash);
        return NULL;
    }

    return hash;
}

// Print the hash as a hexadecimal string
void print_hash(const unsigned char* hash) {
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

int main() {
    // Sample data to hash
    const char* data = "Sample data to hash";
    size_t data_len = strlen(data);

    // Calculate the hash using the custom hash function
    unsigned char* hash = custom_hash((const unsigned char*)data, data_len);
    if (hash == NULL) {
        fprintf(stderr, "Failed to calculate hash\n");
        return EXIT_FAILURE;
    }

    // Print the hash
    printf("Hash: ");
    print_hash(hash);

    // Free the allocated memory
    free(hash);

    return EXIT_SUCCESS;
}