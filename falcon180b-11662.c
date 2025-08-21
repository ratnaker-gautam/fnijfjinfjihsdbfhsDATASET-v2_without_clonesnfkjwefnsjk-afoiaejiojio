//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 32

typedef struct {
    unsigned char hash[HASH_SIZE];
    int length;
} hash_t;

void hash_init(hash_t *hash) {
    memset(hash->hash, 0, HASH_SIZE);
    hash->length = 0;
}

void hash_update(hash_t *hash, const unsigned char *data, int length) {
    if (hash->length + length > HASH_SIZE) {
        hash_final(hash);
    }
    hash_t temp_hash;
    memcpy(temp_hash.hash, hash->hash, HASH_SIZE);
    memcpy(temp_hash.hash + hash->length, data, length);
    hash->length += length;
    hash_init(hash);
    hash_update(hash, temp_hash.hash, HASH_SIZE);
}

void hash_final(hash_t *hash) {
    unsigned char padding[HASH_SIZE - 1];
    memset(padding, 0x80, HASH_SIZE - 1);
    padding[HASH_SIZE - 2] = 0x00;
    hash_update(hash, padding, HASH_SIZE - 1);
    hash_update(hash, padding, 1);
}

void hash_print(const hash_t *hash) {
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", hash->hash[i]);
    }
}

int main() {
    unsigned char message[] = "Hello, world!";
    hash_t hash;
    hash_init(&hash);
    hash_update(&hash, message, strlen(message));
    hash_final(&hash);
    hash_print(&hash);
    return 0;
}