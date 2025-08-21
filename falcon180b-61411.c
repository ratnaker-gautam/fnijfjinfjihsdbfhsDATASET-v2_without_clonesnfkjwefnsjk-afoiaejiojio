//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 256

typedef struct {
    unsigned char hash[HASH_SIZE];
    int hash_size;
} hash_t;

// Function to initialize the hash
void hash_init(hash_t *hash, int hash_size) {
    memset(hash->hash, 0, hash_size);
    hash->hash_size = hash_size;
}

// Function to update the hash
void hash_update(hash_t *hash, unsigned char *data, int data_size) {
    int i, j, index;

    for (i = 0; i < data_size; i++) {
        index = (hash->hash_size - 1) & (i % hash->hash_size);
        hash->hash[index] ^= data[i];
    }
}

// Function to finalize the hash
void hash_final(hash_t *hash, unsigned char *digest) {
    int i, j;
    unsigned char temp[HASH_SIZE];

    for (i = 0; i < hash->hash_size; i++) {
        temp[i] = hash->hash[i];
    }

    for (i = 0; i < hash->hash_size; i++) {
        hash->hash[i] = 0;
    }

    for (i = 0; i < hash->hash_size; i++) {
        for (j = 0; j < 8; j++) {
            hash->hash[i] |= (temp[i + j * hash->hash_size] << (8 * j));
        }
    }

    for (i = 0; i < hash->hash_size; i++) {
        sprintf(&digest[i * 2], "%02x", hash->hash[i]);
    }
}

int main() {
    unsigned char data[] = "The quick brown fox jumps over the lazy dog. ";
    int data_size = strlen((char *)data);
    hash_t hash;
    unsigned char digest[HASH_SIZE * 2 + 1];

    hash_init(&hash, HASH_SIZE);
    hash_update(&hash, data, data_size);
    hash_final(&hash, digest);

    printf("Hash: %s\n", digest);

    return 0;
}