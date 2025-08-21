//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define HASH_LENGTH 32
#define HASH_BLOCK_SIZE 64
#define HASH_ROUNDS 1000

struct hash_state {
    unsigned char hash[HASH_LENGTH];
    size_t length;
    size_t rounds;
    bool final;
};

void hash_init(struct hash_state *state) {
    state->length = 0;
    state->rounds = HASH_ROUNDS;
    state->final = false;
    memset(state->hash, 0, HASH_LENGTH);
}

void hash_update(struct hash_state *state, const void *data, size_t length) {
    const unsigned char *input = (const unsigned char *)data;
    while (length > 0) {
        if (state->length == 0 && state->final) {
            memset(state->hash, 0, HASH_LENGTH);
            state->final = false;
        }
        size_t copy_length = (length > HASH_BLOCK_SIZE)? HASH_BLOCK_SIZE : length;
        memcpy(state->hash + state->length, input, copy_length);
        state->length += copy_length;
        length -= copy_length;
    }
}

void hash_final(struct hash_state *state, unsigned char *digest) {
    if (!state->final) {
        state->hash[state->length++] = 0x80;
        while (state->length % HASH_BLOCK_SIZE!= 0) {
            state->hash[state->length++] = 0;
        }
        state->final = true;
    }
    for (size_t i = 0; i < HASH_LENGTH; i++) {
        sprintf(&digest[i*2], "%02x", state->hash[i]);
    }
}

int main() {
    struct hash_state state;
    hash_init(&state);
    const char *message = "Hello, world!";
    hash_update(&state, message, strlen(message));
    char hash[HASH_LENGTH*2+1];
    hash_final(&state, hash);
    printf("Hash: %s\n", hash);
    return 0;
}