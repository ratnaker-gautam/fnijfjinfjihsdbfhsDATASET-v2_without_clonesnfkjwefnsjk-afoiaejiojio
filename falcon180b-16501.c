//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: multiplayer
// C Cryptographic hash function example program in a multiplayer style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define HASH_SIZE 32 // 256-bit hash

typedef struct {
    unsigned char hash[HASH_SIZE];
    int len;
} hash_t;

void hash_init(hash_t *hash) {
    memset(hash->hash, 0, HASH_SIZE);
    hash->len = 0;
}

void hash_update(hash_t *hash, const void *data, size_t len) {
    hash_t temp_hash;
    hash_init(&temp_hash);
    hash_update(&temp_hash, data, len);
    hash_final(&temp_hash, hash->hash);
    hash->len += temp_hash.len;
}

void hash_final(hash_t *hash, unsigned char *digest) {
    int i;
    unsigned char temp_hash[HASH_SIZE];
    hash_t temp_struct;

    hash_update(&temp_struct, (const void *)"\200", 1);
    hash_final(&temp_struct, temp_hash);

    for (i = 0; i < HASH_SIZE; i++) {
        digest[i] = temp_hash[i];
    }
}

int main() {
    hash_t hash1, hash2;
    hash_init(&hash1);
    hash_init(&hash2);

    char message1[] = "Hello, world!";
    char message2[] = "This is a secret message.";

    hash_update(&hash1, (const void *)message1, strlen(message1));
    hash_update(&hash2, (const void *)message2, strlen(message2));

    unsigned char digest1[HASH_SIZE];
    unsigned char digest2[HASH_SIZE];

    hash_final(&hash1, digest1);
    hash_final(&hash2, digest2);

    int i;
    for (i = 0; i < HASH_SIZE; i++) {
        printf("%02x", digest1[i]);
    }
    printf("\n");

    for (i = 0; i < HASH_SIZE; i++) {
        printf("%02x", digest2[i]);
    }
    printf("\n");

    if (memcmp(digest1, digest2, HASH_SIZE) == 0) {
        printf("Messages match!\n");
    } else {
        printf("Messages do not match.\n");
    }

    return 0;
}