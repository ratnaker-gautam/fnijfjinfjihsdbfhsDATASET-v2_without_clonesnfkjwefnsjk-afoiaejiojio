//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

void print_hash(unsigned char hash[]) {
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

void compute_sha256(const char *input) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256_CTX sha256;
    
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, input, strlen(input));
    SHA256_Final(hash, &sha256);
    
    printf("SHA-256 hash of '%s': ", input);
    print_hash(hash);
}

int main() {
    char input[256];
    printf("Welcome to the SHA-256 Hash Generator!\n");
    
    while (1) {
        printf("Please enter a string to hash (or 'exit' to quit): ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Error reading input. Exiting.\n");
            break;
        }
        
        // Remove newline character from input
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }
        
        // Exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }
        
        // Compute and display the SHA-256 hash
        compute_sha256(input);
        printf("\n");
    }

    return 0;
}