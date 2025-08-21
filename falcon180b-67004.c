//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 64
#define BLOCK_SIZE 64

typedef struct {
    unsigned char state[HASH_SIZE];
    unsigned int length;
} hash_t;

void hash_init(hash_t* hash) {
    memset(hash, 0, sizeof(hash_t));
}

void hash_update(hash_t* hash, const unsigned char* data, unsigned int len) {
    unsigned int i;
    unsigned int j;
    unsigned int index;

    for (i = 0; i < len; i++) {
        hash->state[hash->length % HASH_SIZE] ^= data[i];
        hash->length++;
    }
}

void hash_final(hash_t* hash, unsigned char* digest) {
    unsigned int i;
    unsigned int index;
    unsigned int padlen;
    unsigned char pad[BLOCK_SIZE];

    padlen = (HASH_SIZE - hash->length % HASH_SIZE) % BLOCK_SIZE;
    memset(pad, padlen, BLOCK_SIZE);
    hash_update(hash, pad, padlen);

    for (i = 0; i < HASH_SIZE; i++) {
        sprintf(&digest[i*2], "%02x", hash->state[i]);
    }
}

int main() {
    hash_t hash;
    unsigned char message[100] = "Hello, world!";
    unsigned char digest[HASH_SIZE*2+1];

    hash_init(&hash);
    hash_update(&hash, message, strlen(message));
    hash_final(&hash, digest);

    printf("Message: %s\n", message);
    printf("Digest: ");
    for (int i = 0; i < HASH_SIZE*2; i++) {
        printf("%02x", digest[i]);
    }
    printf("\n");

    return 0;
}