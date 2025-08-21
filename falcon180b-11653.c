//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 256

typedef struct {
    unsigned char hash[HASH_SIZE];
    int length;
} hash_t;

static void hash_init(hash_t *hash) {
    memset(hash->hash, 0, HASH_SIZE);
    hash->length = 0;
}

static void hash_update(hash_t *hash, const unsigned char *data, int length) {
    int i;
    for (i = 0; i < length; i++) {
        hash->hash[hash->length++] ^= data[i];
    }
}

static void hash_final(hash_t *hash, unsigned char *digest) {
    int i;
    for (i = 0; i < HASH_SIZE; i++) {
        digest[i] = hash->hash[i];
    }
}

int main() {
    char input[1024];
    printf("Enter a string to hash: ");
    fgets(input, sizeof(input), stdin);

    hash_t hash;
    hash_init(&hash);

    hash_update(&hash, (unsigned char*)input, strlen(input));

    unsigned char digest[HASH_SIZE];
    hash_final(&hash, digest);

    printf("Hash: ");
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", digest[i]);
    }
    printf("\n");

    return 0;
}