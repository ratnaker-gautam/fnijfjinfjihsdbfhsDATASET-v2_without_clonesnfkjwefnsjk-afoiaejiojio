//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define HASH_LENGTH 32

typedef struct {
    char *key;
    unsigned char hash[HASH_LENGTH];
} hash_t;

hash_t *hash_create(char *key) {
    hash_t *hash = malloc(sizeof(hash_t));
    strcpy(hash->key, key);
    hash_generate(hash);
    return hash;
}

void hash_generate(hash_t *hash) {
    unsigned char *key_bytes = (unsigned char *)hash->key;
    unsigned int key_length = strlen(hash->key);
    unsigned int i;

    for (i = 0; i < HASH_LENGTH; i++) {
        hash->hash[i] = i;
    }

    for (i = 0; i < key_length; i++) {
        hash->hash[i % HASH_LENGTH] ^= key_bytes[i];
    }
}

void hash_destroy(hash_t *hash) {
    free(hash);
}

void hash_print(hash_t *hash) {
    int i;
    for (i = 0; i < HASH_LENGTH; i++) {
        printf("%02x", hash->hash[i]);
    }
    printf("\n");
}

hash_t *hash_replicate(hash_t *hash) {
    hash_t *new_hash = malloc(sizeof(hash_t));
    strcpy(new_hash->key, hash->key);
    memcpy(new_hash->hash, hash->hash, HASH_LENGTH);
    return new_hash;
}

int main() {
    hash_t *hash1 = hash_create("Hello, world!");
    hash_print(hash1);

    hash_t *hash2 = hash_replicate(hash1);
    hash_print(hash2);

    hash_destroy(hash1);
    hash_destroy(hash2);

    return 0;
}