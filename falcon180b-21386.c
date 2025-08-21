//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 32
#define BLOCK_SIZE 64
#define ROUNDS 1000

typedef struct {
    unsigned char state[HASH_SIZE];
    unsigned int rounds;
} hash_state;

void hash_init(hash_state *state) {
    for (int i = 0; i < HASH_SIZE; i++) {
        state->state[i] = 0;
    }
    state->rounds = 0;
}

void hash_update(hash_state *state, const unsigned char *data, size_t len) {
    for (size_t i = 0; i < len; i += BLOCK_SIZE) {
        unsigned char block[BLOCK_SIZE];
        memcpy(block, data + i, BLOCK_SIZE < len - i? BLOCK_SIZE : len - i);
        hash_process_block(state, block);
    }
}

void hash_process_block(hash_state *state, const unsigned char *block) {
    for (int i = 0; i < BLOCK_SIZE; i += 4) {
        int j = 0;
        unsigned int word = 0;
        for (int k = 0; k < 4; k++) {
            word |= block[i + k] << (8 * k);
        }
        state->state[j++] ^= word;
    }
    state->rounds++;
}

void hash_final(hash_state *state, unsigned char *hash) {
    unsigned char padding[BLOCK_SIZE];
    memset(padding, 0, BLOCK_SIZE);
    padding[BLOCK_SIZE - 1] = 0x80;
    hash_update(state, padding, BLOCK_SIZE);
    while (state->rounds % ROUNDS!= 0) {
        hash_update(state, padding, BLOCK_SIZE);
    }
    for (int i = 0; i < HASH_SIZE; i++) {
        hash[i] = state->state[i];
    }
}

int main() {
    unsigned char data[] = "Hello, world!";
    hash_state state;
    hash_init(&state);
    hash_update(&state, data, strlen(data));
    unsigned char hash[HASH_SIZE];
    hash_final(&state, hash);
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
    return 0;
}