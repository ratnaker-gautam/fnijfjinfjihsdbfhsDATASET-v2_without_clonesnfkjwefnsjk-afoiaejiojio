//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_LENGTH 16
#define BLOCK_SIZE 64

typedef struct {
    unsigned char state[HASH_LENGTH];
    unsigned char buffer[BLOCK_SIZE];
    unsigned int length;
} hash_t;

void hash_init(hash_t *hash) {
    memset(hash->state, 0, HASH_LENGTH);
    memset(hash->buffer, 0, BLOCK_SIZE);
    hash->length = 0;
}

void hash_update(hash_t *hash, const unsigned char *data, unsigned int len) {
    unsigned int i, j;

    for (i = 0; i < len; i++) {
        hash->buffer[hash->length++] = data[i];

        if (hash->length == BLOCK_SIZE) {
            hash_process(hash);
        }
    }
}

void hash_process(hash_t *hash) {
    unsigned int i, j;
    unsigned char temp;

    for (i = 0; i < HASH_LENGTH; i++) {
        temp = hash->state[i];

        for (j = 0; j < BLOCK_SIZE; j++) {
            hash->buffer[j] ^= temp;
        }

        hash->state[i] = hash->buffer[j - 1] + hash->buffer[j - 2] + hash->buffer[j - 3] + hash->buffer[j - 4];
    }

    memset(hash->buffer, 0, BLOCK_SIZE);
    hash->length = 0;
}

void hash_final(hash_t *hash, unsigned char *digest) {
    unsigned int i;
    unsigned char temp[BLOCK_SIZE];

    for (i = 0; i < HASH_LENGTH; i++) {
        temp[i] = hash->state[i];
    }

    hash->state[HASH_LENGTH - 1] = 0x80;

    for (i = 0; i < HASH_LENGTH; i++) {
        hash->buffer[i] = 0;
    }

    hash->length = HASH_LENGTH;

    hash_process(hash);

    for (i = 0; i < HASH_LENGTH; i++) {
        digest[i] = temp[i];
    }
}

int main() {
    hash_t hash;
    unsigned char input[] = "Hello, world!";
    unsigned char digest[HASH_LENGTH];

    hash_init(&hash);
    hash_update(&hash, input, strlen(input));
    hash_final(&hash, digest);

    printf("Input: %s\n", input);
    printf("Digest: ");

    for (int i = 0; i < HASH_LENGTH; i++) {
        printf("%02x ", digest[i]);
    }

    printf("\n");

    return 0;
}