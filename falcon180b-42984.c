//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: multivariable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define HASH_SIZE 32
#define BLOCK_SIZE 64
#define NUM_ROUNDS 64

typedef struct {
    unsigned char hash[HASH_SIZE];
    unsigned int length;
} hash_t;

void hash_init(hash_t *hash) {
    memset(hash->hash, 0, HASH_SIZE);
    hash->length = 0;
}

void hash_update(hash_t *hash, unsigned char *data, unsigned int len) {
    for (int i = 0; i < len; i++) {
        hash->hash[hash->length % HASH_SIZE] ^= data[i];
        hash->length++;
    }
}

void hash_final(hash_t *hash, unsigned char *digest) {
    unsigned char padding[BLOCK_SIZE];
    memset(padding, 0, BLOCK_SIZE);
    padding[0] = 0x80;
    padding[BLOCK_SIZE - 1] = hash->length % 256;
    hash_update(hash, padding, BLOCK_SIZE);

    for (int i = 0; i < NUM_ROUNDS; i++) {
        hash_update(hash, hash->hash, HASH_SIZE);
    }

    memcpy(digest, hash->hash, HASH_SIZE);
}

int main() {
    unsigned char message[] = "Hello, world!";
    unsigned char digest[HASH_SIZE];

    hash_t hash;
    hash_init(&hash);
    hash_update(&hash, message, strlen(message));
    hash_final(&hash, digest);

    printf("Message: %s\n", message);
    printf("Digest: ");
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", digest[i]);
    }
    printf("\n");

    return 0;
}