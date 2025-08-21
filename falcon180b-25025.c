//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_LENGTH 64

typedef struct hash_state {
    unsigned char state[HASH_LENGTH];
    unsigned int length;
} hash_state;

void hash_init(hash_state *state) {
    memset(state->state, 0, HASH_LENGTH);
    state->length = 0;
}

void hash_update(hash_state *state, const unsigned char *data, size_t len) {
    unsigned int i, j;
    for (i = 0; i < len; i++) {
        state->state[state->length % HASH_LENGTH] ^= data[i];
        state->length++;
        if (state->length % HASH_LENGTH == 0) {
            for (j = 0; j < HASH_LENGTH; j++) {
                state->state[j] += state->state[(j + 1) % HASH_LENGTH];
            }
        }
    }
}

void hash_final(hash_state *state, unsigned char *hash) {
    unsigned int i;
    for (i = 0; i < HASH_LENGTH; i++) {
        hash[i] = state->state[i];
    }
}

int main() {
    hash_state state;
    hash_init(&state);

    const unsigned char *input = "This is a test string for the hash function.";
    size_t input_len = strlen(input);

    hash_update(&state, (const unsigned char *)input, input_len);
    unsigned char hash[HASH_LENGTH];
    hash_final(&state, hash);

    printf("Input: %s\n", input);
    printf("Hash: ");
    for (int i = 0; i < HASH_LENGTH; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");

    return 0;
}