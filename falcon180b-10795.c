//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define HASH_LENGTH 64
#define BLOCK_LENGTH 16

typedef struct {
    unsigned char hash[HASH_LENGTH];
    int length;
} hash_t;

void hash_init(hash_t* hash) {
    for (int i = 0; i < HASH_LENGTH; i++) {
        hash->hash[i] = 0;
    }
    hash->length = 0;
}

void hash_update(hash_t* hash, const unsigned char* data, int length) {
    for (int i = 0; i < length; i++) {
        hash->hash[hash->length % HASH_LENGTH] ^= data[i];
        hash->length++;
    }
}

void hash_final(hash_t* hash, unsigned char* digest) {
    for (int i = 0; i < HASH_LENGTH; i++) {
        digest[i] = hash->hash[i];
    }
}

int main() {
    char input[1024];
    printf("Enter input: ");
    fgets(input, 1024, stdin);

    hash_t hash;
    hash_init(&hash);
    hash_update(&hash, (const unsigned char*)input, strlen(input));
    unsigned char digest[HASH_LENGTH];
    hash_final(&hash, digest);

    for (int i = 0; i < HASH_LENGTH; i++) {
        printf("%02x", digest[i]);
    }
    printf("\n");

    return 0;
}