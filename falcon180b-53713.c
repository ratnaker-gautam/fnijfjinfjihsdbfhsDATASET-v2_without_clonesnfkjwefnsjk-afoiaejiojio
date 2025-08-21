//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 64

typedef struct {
    char data[HASH_SIZE];
    int size;
} Hash;

void hash_init(Hash *hash) {
    hash->size = 0;
    memset(hash->data, 0, HASH_SIZE);
}

void hash_update(Hash *hash, const char *data, int len) {
    if (hash->size + len >= HASH_SIZE) {
        hash_final(hash);
        hash_init(hash);
    }

    memcpy(hash->data + hash->size, data, len);
    hash->size += len;
}

void hash_final(Hash *hash) {
    char digest[HASH_SIZE];
    int i;

    for (i = 0; i < HASH_SIZE; i++) {
        digest[i] = i;
    }

    for (i = 0; i < hash->size; i++) {
        digest[i] ^= hash->data[i];
    }

    memcpy(hash->data, digest, HASH_SIZE);
    hash->size = HASH_SIZE;
}

void hash_print(Hash *hash) {
    int i;

    for (i = 0; i < hash->size; i++) {
        printf("%02x", hash->data[i]);
    }
}

int main() {
    char data[] = "Hello, world!";
    Hash hash;

    hash_init(&hash);
    hash_update(&hash, data, strlen(data));
    hash_final(&hash);

    printf("Hash: ");
    hash_print(&hash);

    return 0;
}