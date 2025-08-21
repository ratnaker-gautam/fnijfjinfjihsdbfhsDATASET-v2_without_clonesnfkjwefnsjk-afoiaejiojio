//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 32

typedef struct {
    unsigned char hash[HASH_SIZE];
    int size;
} hash_t;

void hash_init(hash_t* hash) {
    memset(hash->hash, 0, HASH_SIZE);
    hash->size = 0;
}

void hash_update(hash_t* hash, const char* data, int len) {
    int i, j;
    unsigned char* buffer = (unsigned char*)malloc(len + hash->size + 1);
    memcpy(buffer, hash->hash, hash->size);
    memcpy(buffer + hash->size, data, len);
    hash->size += len;
    for (i = 0, j = 0; i < hash->size; i++) {
        j = (j + buffer[i] + 0x9e3779b9) % HASH_SIZE;
        hash->hash[j] = hash->hash[j] ^ buffer[i];
    }
    free(buffer);
}

void hash_final(hash_t* hash, char* digest) {
    int i, padlen = (HASH_SIZE - 1) - (hash->size % HASH_SIZE);
    char pad = 0x80;
    hash_update(hash, &pad, 1);
    while (hash->size % HASH_SIZE!= 0) {
        hash_update(hash, &pad, 1);
    }
    for (i = 0; i < HASH_SIZE; i++) {
        sprintf(&digest[i*2], "%02x", hash->hash[i]);
    }
}

int main() {
    hash_t hash;
    hash_init(&hash);
    char* data = "The quick brown fox jumps over the lazy dog.";
    hash_update(&hash, data, strlen(data));
    char digest[HASH_SIZE*2+1];
    hash_final(&hash, digest);
    printf("Hash: %s\n", digest);
    return 0;
}