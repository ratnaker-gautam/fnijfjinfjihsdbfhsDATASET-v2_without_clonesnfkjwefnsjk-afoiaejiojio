//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>
#include <openssl/sha.h>

#define SHA256_DIGEST_LENGTH 32
#define SHA256_BLOCK_LENGTH 64
#define HASH_SIZE 16
#define HASH_LENGTH 32

typedef struct {
    char *message;
    char *hash;
} hash_t;

hash_t *create_hash(char *message) {
    hash_t *hash = malloc(sizeof(hash_t));
    hash->message = strdup(message);
    hash->hash = malloc(SHA256_DIGEST_LENGTH * sizeof(char));
    hash_message(hash);
    return hash;
}

void hash_message(hash_t *hash) {
    SHA256_CTX ctx;
    SHA256_Init(&ctx);
    SHA256_Update(&ctx, hash->message, strlen(hash->message));
    SHA256_Final(hash->hash, &ctx);
}

void print_hash(hash_t *hash) {
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        printf("%02x", hash->hash[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    char *message = "My love for you is like a romantic poem, it is timeless and forever in my heart.";
    hash_t *hash = create_hash(message);
    printf("Original Message: %s\n", message);
    printf("SHA256 Hash: ");
    print_hash(hash);
    free(hash->message);
    free(hash->hash);
    free(hash);
    return 0;
}