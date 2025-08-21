//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: curious
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define HASH_LENGTH 64
#define BLOCK_LENGTH 16

typedef struct {
    unsigned char state[HASH_LENGTH];
    int index;
} hash_t;

void hash_init(hash_t *hash) {
    memset(hash->state, 0, HASH_LENGTH);
    hash->index = 0;
}

void hash_update(hash_t *hash, const unsigned char *data, int length) {
    int i;
    for (i = 0; i < length; i++) {
        hash->state[hash->index] ^= data[i];
        hash->index = (hash->index + 1) % HASH_LENGTH;
        if (hash->index == 0) {
            hash->index = 1;
        }
    }
}

void hash_final(hash_t *hash, unsigned char *digest) {
    int i;
    unsigned char pad = 0x80;
    hash_update(hash, &pad, 1);
    while (hash->index % BLOCK_LENGTH!= 0) {
        hash_update(hash, &pad, 1);
    }
    for (i = 0; i < HASH_LENGTH; i++) {
        sprintf(&digest[i * 2], "%02x", hash->state[i]);
    }
    digest[HASH_LENGTH * 2] = '\0';
}

int main() {
    hash_t hash;
    hash_init(&hash);
    const char *message = "Hello, world!";
    hash_update(&hash, (const unsigned char *)message, strlen(message));
    unsigned char digest[HASH_LENGTH * 2 + 1];
    hash_final(&hash, digest);
    printf("Hash: %s\n", digest);
    return 0;
}