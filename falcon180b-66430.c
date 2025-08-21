//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define HASH_SIZE 32
#define HASH_BLOCK_SIZE 64

typedef struct {
    unsigned char hash[HASH_SIZE];
    int size;
} hash_t;

void hash_init(hash_t* hash) {
    memset(hash->hash, 0, HASH_SIZE);
    hash->size = 0;
}

void hash_update(hash_t* hash, const void* data, int size) {
    int i = hash->size;
    hash->size += size;
    if (i + size >= HASH_BLOCK_SIZE) {
        hash_final(hash);
        i = 0;
    }
    memcpy(hash->hash + i, data, size);
}

void hash_final(hash_t* hash) {
    unsigned char padding[HASH_BLOCK_SIZE];
    int i = hash->size;
    memset(padding, 0, HASH_BLOCK_SIZE - i);
    padding[HASH_BLOCK_SIZE - 1] = 0x80;
    hash_update(hash, padding, HASH_BLOCK_SIZE - i);
    hash->hash[HASH_SIZE - 1] = hash->size * 8;
}

void hash_digest(hash_t* hash, char* digest) {
    int i;
    for (i = 0; i < HASH_SIZE; i++) {
        sprintf(&digest[i*2], "%02x", hash->hash[i]);
    }
}

int main() {
    char input[1000];
    hash_t hash;
    hash_init(&hash);

    printf("Enter input: ");
    fgets(input, sizeof(input), stdin);

    hash_update(&hash, input, strlen(input));

    char digest[HASH_SIZE*2+1];
    hash_digest(&hash, digest);

    printf("SHA-256 hash: %s\n", digest);

    return 0;
}