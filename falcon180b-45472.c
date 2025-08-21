//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 32

typedef struct {
    unsigned char hash[HASH_SIZE];
    size_t hash_len;
} hash_t;

hash_t hash_init() {
    hash_t hash;
    memset(hash.hash, 0, HASH_SIZE);
    hash.hash_len = 0;
    return hash;
}

void hash_update(hash_t *hash, const unsigned char *data, size_t len) {
    size_t i = 0;
    while (len > 0) {
        hash->hash[hash->hash_len % HASH_SIZE] ^= data[i++];
        hash->hash_len++;
        len--;
    }
}

void hash_final(hash_t *hash, unsigned char digest[HASH_SIZE]) {
    for (int i = 0; i < HASH_SIZE; i++) {
        digest[i] = hash->hash[i];
    }
}

int main() {
    hash_t hash = hash_init();
    const char *message = "Hello, world!";
    size_t message_len = strlen(message);

    hash_update(&hash, (const unsigned char *)message, message_len);
    unsigned char digest[HASH_SIZE];
    hash_final(&hash, digest);

    printf("Digest: ");
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", digest[i]);
    }
    printf("\n");

    return 0;
}