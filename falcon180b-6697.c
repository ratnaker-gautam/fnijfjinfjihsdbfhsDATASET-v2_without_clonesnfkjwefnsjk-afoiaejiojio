//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 64

typedef struct {
    unsigned char hash[HASH_SIZE];
    int hash_len;
} Hash;

void hash_init(Hash* hash) {
    memset(hash->hash, 0, HASH_SIZE);
    hash->hash_len = 0;
}

void hash_update(Hash* hash, const unsigned char* data, int len) {
    int i;
    for (i = 0; i < len; i++) {
        hash->hash[hash->hash_len % HASH_SIZE] ^= data[i];
        hash->hash_len++;
    }
}

void hash_final(Hash* hash, unsigned char* digest) {
    int i;
    unsigned char pad = 0x80;
    unsigned char msglen[4];
    msglen[0] = (unsigned char)(hash->hash_len >> 24);
    msglen[1] = (unsigned char)(hash->hash_len >> 16);
    msglen[2] = (unsigned char)(hash->hash_len >> 8);
    msglen[3] = (unsigned char)hash->hash_len;
    hash_update(hash, msglen, 4);
    while ((hash->hash_len % 512)!= 448) {
        hash_update(hash, &pad, 1);
    }
    for (i = 0; i < HASH_SIZE; i++) {
        digest[i] = hash->hash[i];
    }
}

int main() {
    Hash hash;
    unsigned char digest[HASH_SIZE];
    const unsigned char* message = "Hello, World!";
    int message_len = strlen((char*)message);

    hash_init(&hash);
    hash_update(&hash, (const unsigned char*)message, message_len);
    hash_final(&hash, digest);

    printf("Message: %s\n", message);
    printf("Digest:");
    for (int i = 0; i < HASH_SIZE; i++) {
        printf(" %02x", digest[i]);
    }
    printf("\n");

    return 0;
}