//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_LENGTH 64
#define BLOCK_SIZE 64

typedef struct {
    unsigned char state[HASH_LENGTH];
    int state_size;
} hash_state;

hash_state hash_init(void) {
    hash_state state = {0};
    state.state_size = 0;
    return state;
}

void hash_update(hash_state *state, const unsigned char *data, int data_size) {
    int i;
    for (i = 0; i < data_size; i++) {
        state->state[state->state_size++] ^= data[i];
    }
}

void hash_final(hash_state *state, unsigned char *digest) {
    int i;
    for (i = state->state_size; i < HASH_LENGTH; i++) {
        state->state[i] = 0;
    }
    for (i = 0; i < HASH_LENGTH; i++) {
        sprintf(&digest[i*2], "%02x", state->state[i]);
    }
}

int main() {
    char input[1024];
    hash_state state = hash_init();

    printf("Enter message: ");
    fgets(input, 1024, stdin);

    hash_update(&state, input, strlen(input));

    unsigned char digest[HASH_LENGTH*2];
    hash_final(&state, digest);

    printf("SHA-256 hash: ");
    for (int i = 0; i < HASH_LENGTH*2; i++) {
        printf("%c", digest[i]);
    }

    return 0;
}