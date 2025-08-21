//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define HASH_LENGTH 64
#define BLOCK_SIZE 64

typedef struct {
    unsigned char hash[HASH_LENGTH];
    int hash_size;
    int index;
} hash_t;

void init_hash(hash_t *hash) {
    memset(hash->hash, 0, HASH_LENGTH);
    hash->hash_size = 0;
    hash->index = 0;
}

void update_hash(hash_t *hash, unsigned char *data, int len) {
    int i = 0;
    while (i < len) {
        if (hash->index == HASH_LENGTH) {
            hash_final(hash);
            hash_init(hash);
        }
        hash->hash[hash->index++] ^= data[i++];
    }
}

void hash_final(hash_t *hash) {
    unsigned char pad[BLOCK_SIZE];
    memset(pad, 0, BLOCK_SIZE);
    pad[0] = 0x80;
    update_hash(hash, pad, BLOCK_SIZE);
    hash->hash_size = HASH_LENGTH;
}

void hash_init(hash_t *hash) {
    memset(hash->hash, 0, HASH_LENGTH);
    hash->hash_size = 0;
    hash->index = 0;
}

void hash_print(hash_t *hash) {
    int i;
    for (i = 0; i < HASH_LENGTH; i++) {
        printf("%02x", hash->hash[i]);
    }
    printf("\n");
}

int main() {
    hash_t hash;
    unsigned char data[] = "This is a test message.";
    int len = strlen((char *)data);

    init_hash(&hash);
    update_hash(&hash, data, len);
    hash_final(&hash);

    hash_print(&hash);

    return 0;
}