//GEMINI-pro DATASET v1.0 Category: Cryptographic hash function ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <openssl/sha.h>

// Define the SHA-256 hash function
unsigned char* sha256(const unsigned char *input, size_t length, unsigned char *output) {
    SHA256_CTX ctx;
    if (!SHA256_Init(&ctx)) {
        return NULL;
    }
    if (!SHA256_Update(&ctx, input, length)) {
        return NULL;
    }
    if (!SHA256_Final(output, &ctx)) {
        return NULL;
    }
    return output;
}

// Generate a random string of specified length
char *random_string(size_t length) {
    char *str = malloc(length + 1);
    if (!str) {
        return NULL;
    }
    for (size_t i = 0; i < length; i++) {
        str[i] = (char)('a' + rand() % 26);
    }
    str[length] = '\0';
    return str;
}

// Print the hash value of a string
void print_hash(const char *input) {
    unsigned char output[SHA256_DIGEST_LENGTH];
    sha256((const unsigned char *)input, strlen(input), output);
    for (size_t i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        printf("%02x", output[i]);
    }
    printf("\n");
}

int main() {
    // Generate a random string
    char *input = random_string(100);
    if (!input) {
        return EXIT_FAILURE;
    }

    // Print the original string
    printf("Original string: %s\n", input);

    // Generate the hash value
    print_hash(input);

    // Free the allocated memory
    free(input);

    return EXIT_SUCCESS;
}