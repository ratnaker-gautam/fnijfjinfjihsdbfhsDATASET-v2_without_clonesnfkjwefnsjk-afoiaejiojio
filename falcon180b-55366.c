//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 32
#define HASH_BLOCK_SIZE 64

typedef struct {
    unsigned char hash[HASH_SIZE];
    unsigned int length;
} hash_t;

// Initialize the hash
void hash_init(hash_t *hash) {
    memset(hash->hash, 0, HASH_SIZE);
    hash->length = 0;
}

// Update the hash with data
void hash_update(hash_t *hash, const unsigned char *data, unsigned int length) {
    hash->length += length;
    while (hash->length % HASH_BLOCK_SIZE == 0) {
        unsigned int i;
        for (i = 0; i < HASH_BLOCK_SIZE; i++) {
            hash->hash[i] = hash->hash[i] ^ data[i];
        }
        data += HASH_BLOCK_SIZE;
        length -= HASH_BLOCK_SIZE;
    }
}

// Finalize the hash and return the result
void hash_final(hash_t *hash, unsigned char *digest) {
    memset(digest, 0, HASH_SIZE);
    hash_update(hash, "\xff", 1);
    hash_update(hash, (unsigned char *)&hash->length, sizeof(hash->length));
    for (int i = 0; i < HASH_SIZE; i++) {
        sprintf(digest+i*2, "%02x", hash->hash[i]);
    }
}

// Main function to test the hash
int main() {
    hash_t hash;
    hash_init(&hash);
    const unsigned char *message = "This is a test message";
    unsigned int message_length = strlen(message);
    hash_update(&hash, (unsigned char *)message, message_length);
    unsigned char digest[HASH_SIZE*2+1];
    hash_final(&hash, digest);
    printf("Hash: %s\n", digest);
    return 0;
}