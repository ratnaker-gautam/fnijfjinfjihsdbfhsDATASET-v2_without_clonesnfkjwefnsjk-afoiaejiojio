//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_LENGTH 64

// Define a struct to hold the hash state
typedef struct {
    unsigned char state[HASH_LENGTH];
    size_t length;
} hash_state;

// Initialize the hash state
void hash_init(hash_state *state) {
    memset(state->state, 0, HASH_LENGTH);
    state->length = 0;
}

// Update the hash state with new data
void hash_update(hash_state *state, const void *data, size_t len) {
    const unsigned char *data_ptr = (const unsigned char *)data;
    for (size_t i = 0; i < len; i++) {
        state->state[state->length % HASH_LENGTH] ^= data_ptr[i];
        state->length++;
    }
}

// Finalize the hash and return the hash value
void hash_final(hash_state *state, unsigned char *hash) {
    memset(hash, 0, HASH_LENGTH);
    for (int i = 0; i < HASH_LENGTH; i++) {
        hash[i] = state->state[i];
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        printf("Error: could not open file '%s'.\n", argv[1]);
        return 1;
    }

    hash_state state;
    hash_init(&state);

    unsigned char buffer[1024];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        hash_update(&state, buffer, bytes_read);
    }

    unsigned char hash[HASH_LENGTH];
    hash_final(&state, hash);

    printf("Hash: ");
    for (int i = 0; i < HASH_LENGTH; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");

    fclose(file);
    return 0;
}