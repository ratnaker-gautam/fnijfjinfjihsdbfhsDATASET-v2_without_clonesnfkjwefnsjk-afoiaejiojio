//MISTRAL-7B DATASET v1.0 Category: Cryptographic hash function ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 32
#define ROTATE_LEFT(x, n) ((x << n) | (x >> (32 - n)))

typedef struct {
    unsigned char hash[HASH_SIZE];
} Hash;

void hash_init(Hash *h) {
    memset(h->hash, 0, HASH_SIZE);
}

void hash_update(Hash *h, const unsigned char *data, size_t len) {
    unsigned int i, bitIndex;
    unsigned char byte;
    unsigned int word;

    for (i = 0; i < len; i++) {
        byte = data[i];
        word = h->hash[0];

        h->hash[0] += byte;
        h->hash[HASH_SIZE - 1] = ROTATE_LEFT(h->hash[HASH_SIZE - 1] + word, 1);

        for (bitIndex = 8; bitIndex; bitIndex--) {
            if (i & (1 << (7 - bitIndex))) {
                word = (word ^ byte) << 1 | word >> 31;
            }
            h->hash[HASH_SIZE - 1] = ROTATE_LEFT(h->hash[HASH_SIZE - 1] + word, 1);
            byte <<= 1;
        }

        for (i = 1; i < HASH_SIZE; i++) {
            h->hash[i] = h->hash[i - 1];
        }
    }
}

void hash_final(Hash *h) {
    unsigned int i;
    unsigned char bits[8];

    if (h->hash[HASH_SIZE - 1] != 0x80) {
        h->hash[HASH_SIZE - 1] = 0x80;
        for (i = 0; i < HASH_SIZE - 1; i++) {
            hash_update(h, (const unsigned char *)&i, sizeof(i));
        }
    }

    for (i = 0; i < 6; i++) {
        bits[i] = h->hash[i * 4 + 3] >> (8 * (3 - i % 3));
    }

    hash_update(h, (const unsigned char *)bits, 6);
}

void hash_print(const Hash *h) {
    size_t i;

    for (i = 0; i < HASH_SIZE; i++) {
        printf("%.2x", h->hash[i]);
    }
    printf("\n");
}

int main(void) {
    Hash h;
    hash_init(&h);
    hash_update(&h, "Hello, World!", 13);
    hash_final(&h);
    hash_print(&h);

    return EXIT_SUCCESS;
}