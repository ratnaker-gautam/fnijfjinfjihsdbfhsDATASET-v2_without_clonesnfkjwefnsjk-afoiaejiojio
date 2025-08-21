//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SIZE 64

typedef struct {
    unsigned char data[SIZE];
    int len;
} hash_t;

void hash_init(hash_t *hash) {
    hash->len = 0;
    for (int i = 0; i < SIZE; i++) {
        hash->data[i] = 0;
    }
}

void hash_update(hash_t *hash, unsigned char *data, int len) {
    for (int i = 0; i < len; i++) {
        hash->data[hash->len] = data[i];
        hash->len++;
        if (hash->len == SIZE) {
            hash_final(hash);
        }
    }
}

void hash_final(hash_t *hash) {
    unsigned char *data = hash->data;
    int len = hash->len;
    hash->len = 0;
    for (int i = 0; i < len; i++) {
        data[i] ^= 0x36;
    }
}

void hash_print(hash_t *hash) {
    for (int i = 0; i < hash->len; i++) {
        printf("%02x", hash->data[i]);
    }
    printf("\n");
}

int main() {
    char *message = "Hello, World!";
    int len = strlen(message);
    hash_t hash;
    hash_init(&hash);
    hash_update(&hash, message, len);
    hash_final(&hash);
    hash_print(&hash);
    return 0;
}