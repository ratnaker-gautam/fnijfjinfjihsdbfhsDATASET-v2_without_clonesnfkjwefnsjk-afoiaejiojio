//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define HASH_SIZE 64

typedef struct {
    unsigned char hash[HASH_SIZE];
    int hash_len;
} hash_t;

void hash_init(hash_t *hash) {
    memset(hash->hash, 0, HASH_SIZE);
    hash->hash_len = 0;
}

void hash_update(hash_t *hash, const unsigned char *data, int len) {
    if (hash->hash_len + len > HASH_SIZE) {
        hash_final(hash);
    }

    for (int i = 0; i < len; ++i) {
        hash->hash[hash->hash_len++] ^= data[i];
    }
}

void hash_final(hash_t *hash) {
    unsigned char pad[HASH_SIZE];
    memset(pad, 0, HASH_SIZE);

    pad[0] = 0x80;
    hash_update(hash, pad, 1);

    hash_update(hash, (const unsigned char *)&hash->hash_len, 8);

    hash_t temp_hash;
    memcpy(&temp_hash, hash, sizeof(hash_t));
    memset(hash, 0, sizeof(hash_t));
    hash_update(hash, temp_hash.hash, temp_hash.hash_len);
}

void hash_print(hash_t *hash) {
    for (int i = 0; i < hash->hash_len; ++i) {
        printf("%02x", hash->hash[i]);
    }
}

int main() {
    hash_t hash;
    hash_init(&hash);

    const char *message = "Hello, World!";
    hash_update(&hash, (const unsigned char *)message, strlen(message));

    hash_final(&hash);

    hash_print(&hash);

    return 0;
}