//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define HASH_LENGTH 32
#define BLOCK_SIZE 64
#define DIGEST_SIZE 20

typedef struct hash_state {
    unsigned char state[HASH_LENGTH];
    int count;
} hash_state;

hash_state hash_init() {
    hash_state state;
    state.count = 0;
    for (int i = 0; i < HASH_LENGTH; i++) {
        state.state[i] = i;
    }
    return state;
}

void hash_update(hash_state *state, const unsigned char *data, int len) {
    int count = state->count;
    int i;
    for (i = 0; i < len; i++) {
        state->count++;
        if (state->count == BLOCK_SIZE) {
            hash_final(state);
            state->count = 0;
        }
        state->state[count % HASH_LENGTH] ^= data[i];
        count++;
    }
}

void hash_final(hash_state *state) {
    unsigned char digest[DIGEST_SIZE];
    int count = state->count % BLOCK_SIZE;
    if (count == 0) {
        count = BLOCK_SIZE;
    }
    state->state[count % HASH_LENGTH] = 0x80;
    state->count += count;
    while (state->count % BLOCK_SIZE!= 0) {
        state->state[state->count % HASH_LENGTH] = 0;
        state->count++;
    }
    for (int i = 0; i < DIGEST_SIZE; i++) {
        digest[i] = state->state[i];
    }
    for (int i = DIGEST_SIZE; i < HASH_LENGTH; i++) {
        state->state[i] = state->state[i - DIGEST_SIZE];
    }
    state->count = 0;
}

void hash_print(const unsigned char *digest) {
    int i;
    for (i = 0; i < DIGEST_SIZE; i++) {
        printf("%02x", digest[i]);
    }
    printf("\n");
}

int main() {
    int len;
    char *data;
    hash_state state;
    hash_init(&state);
    printf("Enter data to hash: ");
    scanf("%s", &data);
    len = strlen(data);
    hash_update(&state, (const unsigned char *)data, len);
    hash_final(&state);
    hash_print(state.state);
    return 0;
}