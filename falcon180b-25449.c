//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 64
#define HASH_BLOCK_SIZE 4096

struct hash_state {
    unsigned char hash[HASH_SIZE];
    unsigned int size;
};

void hash_init(struct hash_state *state) {
    memset(state->hash, 0, HASH_SIZE);
    state->size = 0;
}

void hash_update(struct hash_state *state, const unsigned char *data, unsigned int len) {
    unsigned int i;
    for (i = 0; i < len; i++) {
        state->hash[state->size % HASH_SIZE] ^= data[i];
        state->size++;
    }
}

void hash_final(struct hash_state *state, unsigned char *digest) {
    unsigned int i;
    unsigned char pad = 0x80;
    unsigned int pad_len = HASH_BLOCK_SIZE - state->size % HASH_BLOCK_SIZE;
    hash_update(state, &pad, 1);
    for (i = 0; i < pad_len; i++) {
        hash_update(state, &pad, 1);
    }
    hash_update(state, state->hash, HASH_SIZE);
    memcpy(digest, state->hash, HASH_SIZE);
}

int main() {
    unsigned char data[] = "This is a test message.";
    unsigned char digest[HASH_SIZE];
    struct hash_state state;

    hash_init(&state);
    hash_update(&state, data, strlen(data));
    hash_final(&state, digest);

    printf("Hash: ");
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02X", digest[i]);
    }
    printf("\n");

    return 0;
}