//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

void compute_sha256(const char *str, unsigned char outputBuffer[SHA256_DIGEST_LENGTH]) {
    SHA256((unsigned char*)str, strlen(str), outputBuffer);
}

void print_sha256(unsigned char hash[SHA256_DIGEST_LENGTH]) {
    for(int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

int main() {
    size_t buffer_size = 1024;
    char *input = (char *)malloc(buffer_size);
    unsigned char hash[SHA256_DIGEST_LENGTH];

    if (input == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }
 
    printf("Welcome to the SHA-256 Hash Generator!\n");
    printf("Enter your strings to compute their SHA-256 hash. Type 'exit' to quit.\n");

    while (1) {
        printf("Enter string: ");
        if (fgets(input, buffer_size, stdin) != NULL) {
            // Remove the newline character from input if present
            input[strcspn(input, "\n")] = 0;

            if (strcmp(input, "exit") == 0) {
                printf("Exiting the program. Goodbye!\n");
                break;
            }

            compute_sha256(input, hash);
            printf("SHA-256 Hash: ");
            print_sha256(hash);
        } else {
            fprintf(stderr, "Error reading input\n");
            break;
        }
    }

    free(input);
    return EXIT_SUCCESS;
}