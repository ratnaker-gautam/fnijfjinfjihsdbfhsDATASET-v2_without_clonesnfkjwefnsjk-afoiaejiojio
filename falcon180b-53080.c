//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 64

typedef struct {
    char *data;
    size_t length;
} HashData;

typedef struct {
    unsigned char hash[HASH_SIZE];
} Hash;

void hash_init(Hash *hash) {
    memset(hash->hash, 0, HASH_SIZE);
}

void hash_update(Hash *hash, const void *data, size_t length) {
    const unsigned char *input = data;
    for (size_t i = 0; i < length; i++) {
        hash->hash[i % HASH_SIZE] ^= input[i];
    }
}

void hash_final(Hash *hash, void *digest) {
    memcpy(digest, hash->hash, HASH_SIZE);
}

int main() {
    HashData data;
    Hash hash;

    hash_init(&hash);

    data.data = "Hello, world!";
    data.length = strlen(data.data);

    hash_update(&hash, data.data, data.length);

    unsigned char digest[HASH_SIZE];
    hash_final(&hash, digest);

    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02X", digest[i]);
    }

    return 0;
}