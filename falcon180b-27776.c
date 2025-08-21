//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define HASH_SIZE 32

typedef struct {
    unsigned char hash[HASH_SIZE];
    int count;
} hash_t;

hash_t hash_init() {
    hash_t hash;
    hash.count = 0;
    memset(hash.hash, 0, HASH_SIZE);
    return hash;
}

void hash_update(hash_t *hash, const unsigned char *data, int len) {
    hash_t new_hash;
    new_hash.count = hash->count + len;
    memcpy(new_hash.hash, hash->hash, HASH_SIZE);
    for (int i = 0; i < len; i++) {
        new_hash.hash[i % HASH_SIZE] ^= data[i];
    }
    memcpy(hash->hash, new_hash.hash, HASH_SIZE);
    hash->count += len;
}

void hash_final(hash_t *hash, unsigned char *digest) {
    unsigned char pad[HASH_SIZE];
    memset(pad, 0x80, HASH_SIZE - 1);
    pad[HASH_SIZE - 1] = 0;
    hash_update(hash, pad, 1);
    memcpy(digest, hash->hash, HASH_SIZE);
}

int main() {
    const unsigned char *data = "Hello, world!";
    int len = strlen((char *)data);
    hash_t hash = hash_init();
    hash_update(&hash, data, len);
    unsigned char digest[HASH_SIZE];
    hash_final(&hash, digest);
    printf("Hash: ");
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", digest[i]);
    }
    printf("\n");
    return 0;
}