//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 32
#define HASH_INIT_VALUE 0xdeadbeef

typedef struct {
    unsigned int hash[5];
    int count;
} hash_state;

void hash_init(hash_state *state) {
    int i;
    for (i = 0; i < 5; i++) {
        state->hash[i] = HASH_INIT_VALUE;
    }
    state->count = 0;
}

void hash_update(hash_state *state, const unsigned char *data, int len) {
    int i;
    for (i = 0; i < len; i++) {
        state->hash[state->count % 5] ^= data[i];
        state->count++;
    }
}

void hash_final(hash_state *state, unsigned char *hash) {
    int i;
    for (i = 0; i < HASH_SIZE; i++) {
        hash[i] = state->hash[i % 5];
    }
}

int main() {
    const unsigned char *data = "Hello, world!";
    int len = strlen((char *)data);
    hash_state state;
    unsigned char hash[HASH_SIZE];

    hash_init(&state);
    hash_update(&state, data, len);
    hash_final(&state, hash);

    printf("Hash: ");
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");

    return 0;
}