//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_LENGTH 32
#define BLOCK_SIZE 64

typedef struct {
    char *data;
    size_t length;
} hash_t;

void hash_init(hash_t *hash) {
    hash->data = (char *) malloc(HASH_LENGTH);
    hash->length = 0;
    memset(hash->data, 0, HASH_LENGTH);
}

void hash_update(hash_t *hash, const char *data, size_t length) {
    if (hash->length + length >= BLOCK_SIZE) {
        hash_final(hash);
    }
    memcpy(hash->data + hash->length, data, length);
    hash->length += length;
}

void hash_final(hash_t *hash) {
    char *data = hash->data;
    size_t length = hash->length;
    hash->length = 0;
    memset(data, 0, HASH_LENGTH);
    for (size_t i = 0; i < length; i += BLOCK_SIZE) {
        char *block = data + i;
        for (size_t j = 0; j < BLOCK_SIZE; j++) {
            if (block[j] == '\0') {
                block[j] = '\x80';
            }
        }
    }
    char *result = (char *) malloc(HASH_LENGTH);
    SHA256((unsigned char *) data, length, (unsigned char *) result);
    memcpy(data, result, HASH_LENGTH);
    free(result);
}

void hash_print(hash_t *hash) {
    for (size_t i = 0; i < HASH_LENGTH; i++) {
        printf("%02x", (unsigned char) hash->data[i]);
    }
    printf("\n");
}

int main() {
    hash_t hash;
    hash_init(&hash);
    hash_update(&hash, "The quick brown fox jumps over the lazy dog. ", 32);
    hash_update(&hash, "The quick brown fox jumps over the lazy dog. ", 32);
    hash_update(&hash, "The quick brown fox jumps over the lazy dog. ", 32);
    hash_final(&hash);
    hash_print(&hash);
    return 0;
}