//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 32

typedef struct hash {
    unsigned char hash[HASH_SIZE];
} hash_t;

void hash_init(hash_t *hash) {
    for (int i = 0; i < HASH_SIZE; i++) {
        hash->hash[i] = 0;
    }
}

void hash_update(hash_t *hash, const unsigned char *data, size_t len) {
    unsigned char buffer[HASH_SIZE];
    size_t index = 0;
    while (len > 0) {
        if (index == HASH_SIZE) {
            hash_final(hash);
            index = 0;
        }
        buffer[index] = data[index];
        index++;
        len--;
    }
    for (int i = 0; i < HASH_SIZE; i++) {
        hash->hash[i] ^= buffer[i];
    }
}

void hash_final(hash_t *hash) {
    unsigned char buffer[HASH_SIZE];
    size_t index = 0;
    while (index < HASH_SIZE) {
        buffer[index] = 0;
        index++;
    }
    buffer[index - 1] = 0x80;
    index--;
    while (index >= 0) {
        hash->hash[index] ^= buffer[index];
        index--;
    }
}

void hash_print(hash_t *hash) {
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", hash->hash[i]);
    }
    printf("\n");
}

int main() {
    char message[] = "Hello, world!";
    hash_t hash;
    hash_init(&hash);
    hash_update(&hash, (unsigned char *)message, strlen(message));
    hash_final(&hash);
    hash_print(&hash);
    return 0;
}