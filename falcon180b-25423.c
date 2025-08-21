//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <openssl/sha.h>

#define HASH_SIZE 32
#define SALT_SIZE 16

// Function to generate a random salt
void generate_salt(unsigned char *salt) {
    unsigned int i;
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    for (i = 0; i < SALT_SIZE; i++) {
        salt[i] = charset[rand() % 62];
    }
    salt[SALT_SIZE - 1] = '\0'; // Add null terminator
}

// Function to hash a string using SHA-256
void hash_string(const char *input, unsigned char *hash, const unsigned char *salt) {
    SHA256_CTX ctx;
    SHA256_Init(&ctx);
    SHA256_Update(&ctx, salt, SALT_SIZE);
    SHA256_Update(&ctx, input, strlen(input));
    SHA256_Final(hash, &ctx);
}

// Function to compare two hashes
int compare_hashes(const unsigned char *hash1, const unsigned char *hash2) {
    return memcmp(hash1, hash2, HASH_SIZE) == 0;
}

int main() {
    unsigned char salt[SALT_SIZE];
    unsigned char hash[HASH_SIZE];
    char input[100];

    // Generate a random salt
    generate_salt(salt);

    // Hash the input string with the salt
    hash_string("password", hash, salt);

    // Print the salt and hash
    printf("Salt: %s\n", salt);
    printf("Hash: ");
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");

    // Verify the hash
    char input_verify[100] = "password";
    unsigned char hash_verify[HASH_SIZE];
    hash_string(input_verify, hash_verify, salt);
    if (compare_hashes(hash, hash_verify)) {
        printf("Verification succeeded!\n");
    } else {
        printf("Verification failed!\n");
    }

    return 0;
}