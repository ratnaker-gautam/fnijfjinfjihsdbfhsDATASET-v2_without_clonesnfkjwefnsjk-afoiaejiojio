//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 64
#define BLOCK_SIZE 64
#define ROUNDS 1000

typedef struct {
    unsigned char hash[HASH_SIZE];
    int hash_len;
} hash_t;

void hash_init(hash_t *hash) {
    hash->hash_len = 0;
    for (int i = 0; i < HASH_SIZE; i++) {
        hash->hash[i] = 0;
    }
}

void hash_update(hash_t *hash, unsigned char *data, int len) {
    if (len == 0) {
        return;
    }
    if (hash->hash_len + len >= HASH_SIZE) {
        hash_final(hash);
        hash_init(hash);
    }
    for (int i = 0; i < len; i++) {
        hash->hash[hash->hash_len++] ^= data[i];
    }
}

void hash_final(hash_t *hash) {
    unsigned char padding[BLOCK_SIZE];
    memset(padding, 0, BLOCK_SIZE);
    padding[0] = 0x80;
    hash_update(hash, padding, BLOCK_SIZE);
    hash->hash[hash->hash_len] = 0;
    for (int i = 0; i < ROUNDS; i++) {
        hash_compress(hash);
    }
}

void hash_compress(hash_t *hash) {
    unsigned char temp[HASH_SIZE];
    memcpy(temp, hash->hash, HASH_SIZE);
    for (int i = 0; i < HASH_SIZE; i++) {
        hash->hash[i] = temp[5 * i + 4] ^ (temp[5 * i + 3] & temp[5 * i + 2]) ^ (temp[5 * i + 1] ^ temp[5 * i]);
    }
}

void hash_print(hash_t *hash) {
    for (int i = 0; i < hash->hash_len; i++) {
        printf("%02x", hash->hash[i]);
    }
    printf("\n");
}

int main() {
    hash_t hash;
    hash_init(&hash);
    hash_update(&hash, "Hello, world!", 13);
    hash_final(&hash);
    hash_print(&hash);
    return 0;
}