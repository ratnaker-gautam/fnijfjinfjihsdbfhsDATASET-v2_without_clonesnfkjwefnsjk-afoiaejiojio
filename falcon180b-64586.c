//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 64

typedef struct {
    unsigned char hash[HASH_SIZE];
    size_t length;
} hash_t;

void hash_init(hash_t *hash) {
    memset(hash->hash, 0, HASH_SIZE);
    hash->length = 0;
}

void hash_update(hash_t *hash, const void *data, size_t length) {
    const unsigned char *input = data;
    hash->length += length;
    while (hash->length % 64!= 0) {
        hash->hash[hash->length++] = 0;
    }
    for (size_t i = 0; i < length; ++i) {
        hash->hash[i / 8] ^= input[i];
    }
}

void hash_final(hash_t *hash, unsigned char *digest) {
    size_t pad = 64 - (hash->length % 64);
    hash->hash[hash->length++] = 0x80;
    while (pad!= 0) {
        hash->hash[hash->length++] = 0;
        --pad;
    }
    for (int i = 0; i < 8; ++i) {
        sprintf(digest + i * 2, "%02x", hash->hash[i]);
    }
}

int main() {
    char *message = "Hello, World!";
    hash_t hash;
    hash_init(&hash);
    hash_update(&hash, message, strlen(message));
    unsigned char digest[16];
    hash_final(&hash, digest);
    printf("SHA-256 hash of \"%s\": ", message);
    for (int i = 0; i < 16; ++i) {
        printf("%02x", digest[i]);
    }
    printf("\n");
    return 0;
}