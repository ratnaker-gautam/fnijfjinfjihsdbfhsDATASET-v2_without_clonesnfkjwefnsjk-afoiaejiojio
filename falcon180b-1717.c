//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: future-proof
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <openssl/sha.h>

#define HASH_DIGEST_LENGTH 64

// Function to hash a message using SHA-256
void hash_message(char* message, unsigned char* digest) {
    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, message, strlen(message));
    SHA256_Final(digest, &sha256);
}

// Function to generate a salt value
void generate_salt(unsigned char* salt, int salt_length) {
    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, "random_string", strlen("random_string"));
    SHA256_Final(salt, &sha256);
}

// Function to hash a password using PBKDF2
void hash_password(char* password, unsigned char* salt, int iterations, unsigned char* hash) {
    SHA256_CTX sha256;
    int hash_length = HASH_DIGEST_LENGTH;
    int output_length = hash_length + 4;
    unsigned char* output = malloc(output_length);
    int i;
    for (i = 0; i < iterations; i++) {
        SHA256_Init(&sha256);
        SHA256_Update(&sha256, password, strlen(password));
        SHA256_Update(&sha256, salt, hash_length);
        SHA256_Final(output, &sha256);
        memcpy(password, output, hash_length);
    }
    memcpy(hash, output, hash_length);
    free(output);
}

int main() {
    char message[] = "Hello, world!";
    unsigned char digest[HASH_DIGEST_LENGTH];
    hash_message(message, digest);
    printf("SHA-256 hash of message: ");
    int i;
    for (i = 0; i < HASH_DIGEST_LENGTH; i++) {
        printf("%02x", digest[i]);
    }
    printf("\n");

    unsigned char salt[HASH_DIGEST_LENGTH];
    generate_salt(salt, HASH_DIGEST_LENGTH);
    printf("Generated salt value: ");
    for (i = 0; i < HASH_DIGEST_LENGTH; i++) {
        printf("%02x", salt[i]);
    }
    printf("\n");

    char password[] = "password";
    unsigned char hash_value[HASH_DIGEST_LENGTH];
    hash_password(password, salt, 1000, hash_value);
    printf("Hashed password: ");
    for (i = 0; i < HASH_DIGEST_LENGTH; i++) {
        printf("%02x", hash_value[i]);
    }
    printf("\n");

    return 0;
}