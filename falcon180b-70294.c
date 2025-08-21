//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_LENGTH 64
#define BLOCK_SIZE 16

typedef struct {
    unsigned char state[HASH_LENGTH];
    size_t count;
} hash_t;

void hash_init(hash_t *hash) {
    memset(hash->state, 0, HASH_LENGTH);
    hash->count = 0;
}

void hash_update(hash_t *hash, const unsigned char *data, size_t len) {
    size_t i, j;

    for (i = 0; i < len; i += BLOCK_SIZE) {
        for (j = 0; j < BLOCK_SIZE && i + j < len; j++) {
            hash->state[j] ^= data[i + j];
        }

        hash_compress(hash);
    }

    hash->count += len;
}

void hash_final(hash_t *hash, unsigned char *digest) {
    unsigned char pad[BLOCK_SIZE];
    size_t i;

    memset(pad, 0x80, BLOCK_SIZE - 1);
    pad[BLOCK_SIZE - 1] = 0x00;

    hash_update(hash, pad, BLOCK_SIZE);

    while (hash->count % HASH_LENGTH!= 0) {
        memset(pad, 0x00, BLOCK_SIZE);
        hash_update(hash, pad, BLOCK_SIZE);
    }

    for (i = 0; i < HASH_LENGTH; i++) {
        sprintf(&digest[i*2], "%02x", hash->state[i]);
    }
}

void hash_compress(hash_t *hash) {
    unsigned char temp[HASH_LENGTH];
    size_t i, j;

    for (i = 0; i < HASH_LENGTH - 4; i += 4) {
        for (j = 0; j < 4; j++) {
            temp[j] = hash->state[i + j];
        }

        hash->state[i + 0] = temp[0] ^ temp[1] ^ temp[2] ^ temp[3];
        hash->state[i + 1] = temp[1] ^ temp[2] ^ temp[3] ^ temp[0];
        hash->state[i + 2] = temp[2] ^ temp[3] ^ temp[0] ^ temp[1];
        hash->state[i + 3] = temp[3] ^ temp[0] ^ temp[1] ^ temp[2];
    }
}

int main() {
    hash_t hash;
    unsigned char input[] = "Hello, world!";
    unsigned char digest[HASH_LENGTH*2+1];

    hash_init(&hash);
    hash_update(&hash, input, strlen(input));
    hash_final(&hash, digest);

    printf("Input: %s\n", input);
    printf("Digest: %s\n", digest);

    return 0;
}