//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_LENGTH 32
#define HASH_MAGIC 0x5a827999

typedef struct {
    unsigned char hash[HASH_LENGTH];
    unsigned int length;
} hash_t;

/*
 * Initialize the hash object
 */
void hash_init(hash_t *hash) {
    memset(hash->hash, 0, HASH_LENGTH);
    hash->length = 0;
}

/*
 * Update the hash with new data
 */
void hash_update(hash_t *hash, const unsigned char *data, unsigned int length) {
    unsigned int i;
    for (i = 0; i < length; i++) {
        hash->hash[hash->length % HASH_LENGTH] ^= data[i];
        hash->length++;
    }
}

/*
 * Finalize the hash and return the result
 */
void hash_final(hash_t *hash, unsigned char *digest) {
    unsigned int i;
    for (i = 0; i < HASH_LENGTH; i++) {
        digest[i] = hash->hash[i];
    }
}

/*
 * Calculate the hash of a string
 */
void hash_string(const char *string, unsigned char *digest) {
    hash_t hash;
    hash_init(&hash);
    hash_update(&hash, (const unsigned char *)string, strlen(string));
    hash_final(&hash, digest);
}

/*
 * Test the hash function
 */
int main() {
    char input[64] = "The quick brown fox jumps over the lazy dog";
    unsigned char hash[HASH_LENGTH];
    hash_string(input, hash);
    printf("Hash: ");
    for (int i = 0; i < HASH_LENGTH; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
    return 0;
}