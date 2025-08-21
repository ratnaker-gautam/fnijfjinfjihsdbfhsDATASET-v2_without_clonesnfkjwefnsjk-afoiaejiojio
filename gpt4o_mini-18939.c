//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

void handleErrors() {
    fprintf(stderr, "An error occurred during the hash computation.\n");
    exit(EXIT_FAILURE);
}

void printHash(unsigned char* hash) {
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

void computeSHA256(const char* input) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256_CTX sha256;
    
    if (SHA256_Init(&sha256) != 1) {
        handleErrors();
    }

    if (SHA256_Update(&sha256, input, strlen(input)) != 1) {
        handleErrors();
    }

    if (SHA256_Final(hash, &sha256) != 1) {
        handleErrors();
    }

    printf("SHA-256 hash of \"%s\": ", input);
    printHash(hash);
}

int main() {
    char input[256];

    printf("Enter a string to hash: ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character if present
    input[strcspn(input, "\n")] = 0;

    computeSHA256(input);

    return 0;
}