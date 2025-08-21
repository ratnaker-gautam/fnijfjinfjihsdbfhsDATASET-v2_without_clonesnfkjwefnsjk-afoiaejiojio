//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 32

// Define a structure for the hash state
typedef struct {
    unsigned char state[HASH_SIZE];
    unsigned int length;
} hash_state;

// Initialize the hash state
void hash_init(hash_state *state) {
    memset(state->state, 0, HASH_SIZE);
    state->length = 0;
}

// Update the hash state with a message
void hash_update(hash_state *state, const unsigned char *message, unsigned int length) {
    unsigned int i;
    for (i = 0; i < length; i++) {
        state->state[state->length % HASH_SIZE] ^= message[i];
        state->length++;
    }
}

// Finalize the hash and return the digest
void hash_final(hash_state *state, unsigned char *digest) {
    unsigned int i;
    for (i = 0; i < HASH_SIZE; i++) {
        digest[i] = state->state[i];
    }
}

// Hash a message using the SHA-256 algorithm
void sha256(const unsigned char *message, unsigned int length, unsigned char *digest) {
    hash_state state;
    hash_init(&state);
    hash_update(&state, message, length);
    hash_final(&state, digest);
}

// Test the hash function
int main() {
    unsigned char message[] = "This is a test message.";
    unsigned char digest[HASH_SIZE];
    sha256(message, strlen(message), digest);
    printf("Message: %s\n", message);
    printf("Digest: ");
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", digest[i]);
    }
    printf("\n");
    return 0;
}