//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define HASH_SIZE 64
#define BLOCK_SIZE 16

typedef struct {
    unsigned char hash[HASH_SIZE];
    size_t length;
} hash_t;

void init_hash(hash_t *hash) {
    memset(hash->hash, 0, HASH_SIZE);
    hash->length = 0;
}

void update_hash(hash_t *hash, const unsigned char *data, size_t len) {
    if (len == 0) return;

    if (hash->length == 0) {
        memcpy(hash->hash, data, len);
        hash->length = len;
    } else {
        size_t remaining = HASH_SIZE - hash->length;
        if (remaining < len) {
            memcpy(hash->hash + hash->length, data, remaining);
            hash->length += remaining;
            update_hash(hash, data + remaining, len - remaining);
        } else {
            memcpy(hash->hash + hash->length, data, len);
            hash->length += len;
        }
    }
}

void finalize_hash(hash_t *hash) {
    unsigned char padding[BLOCK_SIZE];
    memset(padding, 0x80, BLOCK_SIZE - 1);
    padding[BLOCK_SIZE - 1] = 0;

    update_hash(hash, padding, BLOCK_SIZE);
}

void print_hash(const hash_t *hash) {
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", hash->hash[i]);
    }
}

int main() {
    hash_t hash;
    init_hash(&hash);

    const char *message = "The game is afoot, Watson!";
    update_hash(&hash, (const unsigned char *)message, strlen(message));

    finalize_hash(&hash);
    print_hash(&hash);

    return 0;
}