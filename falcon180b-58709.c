//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define HASH_SIZE 32 // size of hash in bytes
#define HASH_DIGEST_SIZE 8 // size of hash digest in hexadecimal characters

typedef struct {
    unsigned char hash[HASH_SIZE];
    unsigned char digest[HASH_DIGEST_SIZE + 1]; // +1 for null terminator
} hash_t;

void hash_init(hash_t *hash) {
    memset(hash, 0, sizeof(hash_t));
}

void hash_update(hash_t *hash, const unsigned char *data, size_t len) {
    if (hash->hash == NULL) {
        hash_init(hash);
    }

    hash_t temp_hash = {0};
    hash_update(&temp_hash, data, len);

    for (int i = 0; i < HASH_SIZE; i++) {
        hash->hash[i] ^= temp_hash.hash[i];
    }
}

void hash_final(hash_t *hash, char *digest) {
    if (hash->hash == NULL) {
        hash_init(hash);
        hash_update(hash, "", 0);
    }

    int i;
    for (i = 0; i < HASH_DIGEST_SIZE; i++) {
        sprintf(&digest[i], "%02x", hash->hash[i]);
    }
    digest[i] = '\0';
}

int main() {
    hash_t hash;
    char digest[HASH_DIGEST_SIZE + 1];

    srand(time(NULL));
    const unsigned char *data = "hello, world!";
    size_t len = strlen((char *)data);

    hash_update(&hash, data, len);
    hash_final(&hash, digest);

    printf("hash of \"%s\": %s\n", data, digest);

    return 0;
}