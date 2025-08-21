//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define HASH_SIZE 64
#define BLOCK_SIZE 64

typedef struct {
    unsigned char hash[HASH_SIZE];
    unsigned int length;
} hash_t;

void hash_init(hash_t *hash) {
    memset(hash->hash, 0, HASH_SIZE);
    hash->length = 0;
}

void hash_update(hash_t *hash, const void *data, unsigned int len) {
    hash->length += len;
    unsigned char *buffer = (unsigned char *)data;
    while (len > 0) {
        if (hash->length % BLOCK_SIZE == 0) {
            hash_final(hash);
        }
        unsigned int n = (len < BLOCK_SIZE)? len : BLOCK_SIZE;
        for (int i = 0; i < n; i++) {
            hash->hash[hash->length % HASH_SIZE] ^= buffer[i];
        }
        len -= n;
        buffer += n;
    }
}

void hash_final(hash_t *hash) {
    unsigned char padding[BLOCK_SIZE];
    memset(padding, 0x80, BLOCK_SIZE);
    padding[BLOCK_SIZE - 1] = 0x80;
    unsigned char msglen[4];
    memcpy(msglen, &hash->length, 4);
    hash_update(hash, padding, BLOCK_SIZE);
    hash_update(hash, msglen, 4);
}

void hash_print(const hash_t *hash) {
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", hash->hash[i]);
    }
}

int main() {
    hash_t hash;
    hash_init(&hash);
    const char *message = "Hello, world!";
    hash_update(&hash, message, strlen(message));
    hash_final(&hash);
    hash_print(&hash);
    return 0;
}