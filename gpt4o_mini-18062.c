//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

#define BUF_SIZE 1024

void print_hash(unsigned char hash[SHA256_DIGEST_LENGTH]) {
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

void compute_sha256(const char *input) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256((unsigned char *)input, strlen(input), hash);
    printf("SHA-256 hash of \"%s\": ", input);
    print_hash(hash);
}

void get_input(char *buffer, size_t size) {
    printf("Enter a string to hash: ");
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = 0;  // Remove newline character if present
    } else {
        fprintf(stderr, "Error reading input.\n");
        exit(EXIT_FAILURE);
    }
}

void hash_file(const char *filename) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Could not open file %s for reading.\n", filename);
        return;
    }

    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    
    unsigned char buffer[BUF_SIZE];
    size_t bytesRead;
    while ((bytesRead = fread(buffer, 1, BUF_SIZE, file)) != 0) {
        SHA256_Update(&sha256, buffer, bytesRead);
    }

    SHA256_Final(hash, &sha256);
    fclose(file);

    printf("SHA-256 hash of file \"%s\": ", filename);
    print_hash(hash);
}

int main(int argc, char *argv[]) {
    char input[BUF_SIZE];

    if (argc == 2) {
        hash_file(argv[1]);
    } else {
        get_input(input, sizeof(input));
        compute_sha256(input);
    }

    return 0;
}