//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 32
#define NUM_ROUNDS 1000

struct hash_state {
    unsigned char hash[HASH_SIZE];
    int index;
};

void hash_init(struct hash_state *state) {
    for (int i = 0; i < HASH_SIZE; i++) {
        state->hash[i] = 0;
    }
    state->index = 0;
}

void hash_update(struct hash_state *state, const char *data, int len) {
    for (int i = 0; i < len; i++) {
        state->hash[state->index] ^= data[i];
        state->index = (state->index + 1) % HASH_SIZE;
    }
}

void hash_final(struct hash_state *state, char *hash_out) {
    for (int i = 0; i < HASH_SIZE; i++) {
        hash_out[i] = state->hash[i];
    }
}

int main() {
    struct hash_state state;
    hash_init(&state);

    char input[] = "Hello, World!";
    hash_update(&state, input, strlen(input));

    char hash[HASH_SIZE];
    hash_final(&state, hash);

    printf("Hash: ");
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");

    return 0;
}