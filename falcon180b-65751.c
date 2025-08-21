//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: complete
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define HASH_SIZE 64
#define BLOCK_SIZE 16

typedef struct {
    unsigned char hash[HASH_SIZE];
    int hash_len;
} hash_t;

void hash_init(hash_t *hash) {
    memset(hash->hash, 0, HASH_SIZE);
    hash->hash_len = 0;
}

void hash_update(hash_t *hash, const unsigned char *data, int len) {
    if (hash->hash_len + len >= HASH_SIZE) {
        hash_final(hash);
        hash_init(hash);
    }

    for (int i = 0; i < len; i++) {
        hash->hash[hash->hash_len++] ^= data[i];
    }
}

void hash_final(hash_t *hash) {
    unsigned char pad[BLOCK_SIZE];
    memset(pad, 0, BLOCK_SIZE);
    pad[BLOCK_SIZE - 1] = 0x80;

    hash_update(hash, pad, BLOCK_SIZE);

    char hex[HASH_SIZE * 2 + 1];
    for (int i = 0; i < HASH_SIZE; i++) {
        sprintf(&hex[i * 2], "%02x", hash->hash[i]);
    }
    hex[HASH_SIZE * 2] = '\0';

    printf("Hash: %s\n", hex);
}

int main() {
    char message[100] = "This is a test message";
    hash_t hash;

    hash_init(&hash);
    hash_update(&hash, (unsigned char *)message, strlen(message));
    hash_final(&hash);

    return 0;
}