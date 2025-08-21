//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define HASH_SIZE 32

typedef struct {
    unsigned char hash[HASH_SIZE];
    int count;
} hash_t;

void hash_init(hash_t *hash) {
    memset(hash->hash, 0, HASH_SIZE);
    hash->count = 0;
}

void hash_update(hash_t *hash, const unsigned char *data, int len) {
    unsigned char temp_hash[HASH_SIZE];
    memcpy(temp_hash, hash->hash, HASH_SIZE);

    for (int i = 0; i < len; i++) {
        temp_hash[i % HASH_SIZE] ^= data[i];
    }

    memcpy(hash->hash, temp_hash, HASH_SIZE);
    hash->count += len;
}

void hash_final(hash_t *hash, unsigned char *digest) {
    unsigned char temp_hash[HASH_SIZE];
    memcpy(temp_hash, hash->hash, HASH_SIZE);

    for (int i = 0; i < HASH_SIZE; i++) {
        temp_hash[i] ^= 0x80;
    }

    memcpy(digest, temp_hash, HASH_SIZE);
}

int main() {
    hash_t hash;
    hash_init(&hash);

    const char *message = "Hello, world!";
    hash_update(&hash, (const unsigned char *)message, strlen(message));

    unsigned char digest[HASH_SIZE];
    hash_final(&hash, digest);

    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", digest[i]);
    }

    return 0;
}