//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_LENGTH 32
#define BLOCK_SIZE 64

typedef struct {
    unsigned char hash[HASH_LENGTH];
    int length;
} hash_t;

hash_t hash_init() {
    hash_t hash = { {0}, 0 };
    return hash;
}

void hash_update(hash_t *hash, const unsigned char *data, int length) {
    int i;
    for (i = 0; i < length; i++) {
        hash->hash[hash->length % HASH_LENGTH] ^= data[i];
        hash->length++;
        if (hash->length % BLOCK_SIZE == 0) {
            hash_transform(hash);
        }
    }
}

void hash_final(hash_t *hash, unsigned char *digest) {
    int i;
    for (i = 0; i < HASH_LENGTH; i++) {
        sprintf(&digest[i*2], "%02x", hash->hash[i]);
    }
    digest[HASH_LENGTH*2] = '\0';
}

void hash_transform(hash_t *hash) {
    unsigned char temp[HASH_LENGTH];
    int i;
    for (i = 0; i < HASH_LENGTH; i++) {
        temp[i] = hash->hash[(i - 1 + HASH_LENGTH) % HASH_LENGTH];
    }
    for (i = 0; i < HASH_LENGTH; i++) {
        hash->hash[i] = temp[i];
    }
}

int main() {
    hash_t hash = hash_init();
    unsigned char data[] = "This is a test message.";
    int length = strlen((char*)data);

    hash_update(&hash, data, length);
    unsigned char digest[HASH_LENGTH*2+1];
    hash_final(&hash, digest);

    printf("Hash: %s\n", digest);

    return 0;
}