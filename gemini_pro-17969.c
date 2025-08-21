//GEMINI-pro DATASET v1.0 Category: Cryptographic hash function ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

// Define the maximum size of the message to be hashed
#define MAX_MESSAGE_SIZE 1024

// Define the size of the SHA-256 hash in bytes
#define SHA256_HASH_SIZE 32

// Declare the SHA-256 hash function
void sha256(unsigned char *message, unsigned int message_size, unsigned char *hash);

// Main function
int main() {
    // Declare a message to be hashed
    char message[] = "This is the message to be hashed";

    // Calculate the size of the message
    unsigned int message_size = strlen(message);

    // Declare a buffer to store the hash
    unsigned char hash[SHA256_HASH_SIZE];

    // Calculate the hash of the message
    sha256((unsigned char *)message, message_size, hash);

    // Print the hash
    printf("The hash of the message is:");
    for (int i = 0; i < SHA256_HASH_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");

    return 0;
}

// SHA-256 hash function
void sha256(unsigned char *message, unsigned int message_size, unsigned char *hash) {
    // Create a SHA-256 context
    SHA256_CTX ctx;
    SHA256_Init(&ctx);

    // Update the context with the message
    SHA256_Update(&ctx, message, message_size);

    // Finalize the context and get the hash
    SHA256_Final(hash, &ctx);
}