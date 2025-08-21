//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: random
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define HASH_LENGTH 32
#define BLOCK_SIZE 64

typedef struct {
    unsigned char hash[HASH_LENGTH];
    int hash_size;
    int block_size;
} hash_t;

void hash_init(hash_t *hash, int hash_size, int block_size) {
    hash->hash_size = hash_size;
    hash->block_size = block_size;
    memset(hash->hash, 0, hash_size);
}

void hash_update(hash_t *hash, unsigned char *data, int length) {
    int i, j;
    unsigned char temp[BLOCK_SIZE];

    for (i = 0; i < length; i += BLOCK_SIZE) {
        for (j = 0; j < BLOCK_SIZE && i + j < length; j++) {
            temp[j] = data[i + j];
        }
        hash_process_block(hash, temp);
    }
}

void hash_final(hash_t *hash, unsigned char *digest) {
    int i;
    unsigned char temp[HASH_LENGTH + BLOCK_SIZE];

    memcpy(temp, hash->hash, hash->hash_size);
    temp[hash->hash_size] = 0x80;

    for (i = hash->hash_size + 1; i < HASH_LENGTH + BLOCK_SIZE; i++) {
        temp[i] = 0;
    }

    hash_process_block(hash, temp);

    memcpy(digest, hash->hash, hash->hash_size);
}

void hash_process_block(hash_t *hash, unsigned char *data) {
    int i, j;
    unsigned char temp[HASH_LENGTH];
    unsigned char w[80];

    for (i = 0; i < BLOCK_SIZE; i += 4) {
        for (j = 0; j < 4 && i + j < BLOCK_SIZE; j++) {
            temp[j] = data[i + j];
        }
        w[i / 4] = (temp[0] << 24) | (temp[1] << 16) | (temp[2] << 8) | temp[3];
    }

    for (i = 0; i < 16; i++) {
        hash->hash[i] ^= w[i];
    }

    for (i = 16; i < 80; i++) {
        temp[i - 16] = hash->hash[i - 3] ^ hash->hash[i - 8] ^ hash->hash[i - 14] ^ hash->hash[i - 16];
    }

    for (i = 0; i < 80; i++) {
        hash->hash[i] ^= temp[i];
    }
}

int main() {
    hash_t hash;
    unsigned char message[] = "Hello, World!";
    unsigned char digest[HASH_LENGTH];

    hash_init(&hash, HASH_LENGTH, BLOCK_SIZE);
    hash_update(&hash, message, strlen(message));
    hash_final(&hash, digest);

    printf("Message: %s\n", message);
    printf("Digest: ");
    for (int i = 0; i < HASH_LENGTH; i++) {
        printf("%02x", digest[i]);
    }
    printf("\n");

    return 0;
}