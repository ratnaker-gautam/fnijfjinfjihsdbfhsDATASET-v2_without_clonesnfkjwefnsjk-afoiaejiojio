//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <openssl/sha.h>

#define HASH_SIZE 64
#define BLOCK_SIZE SHA256_DIGEST_LENGTH

typedef struct {
    unsigned char hash[HASH_SIZE];
    unsigned int length;
} Hash;

int hash_init(Hash *hash) {
    memset(hash->hash, 0, HASH_SIZE);
    hash->length = 0;
    return 1;
}

int hash_update(Hash *hash, const unsigned char *data, unsigned int len) {
    if (hash->length + len > BLOCK_SIZE) {
        SHA256_Update(&hash->hash, data, BLOCK_SIZE - hash->length);
        SHA256_Final(&hash->hash, hash->hash);
        hash->length = 0;
    }

    SHA256_Update(&hash->hash, data, len);
    hash->length += len;

    return 1;
}

int hash_final(Hash *hash, unsigned char *digest) {
    if (hash->length > 0) {
        SHA256_Update(&hash->hash, (unsigned char *)"\200", 1);
        SHA256_Final(&hash->hash, hash->hash);
    }

    memcpy(digest, hash->hash, HASH_SIZE);

    return 1;
}

int main() {
    Hash hash;
    unsigned char message[100] = "Hello, world!";
    unsigned char digest[HASH_SIZE];

    hash_init(&hash);
    hash_update(&hash, message, strlen(message));
    hash_final(&hash, digest);

    printf("Message: %s\n", message);
    printf("Digest : ");
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", digest[i]);
    }
    printf("\n");

    return 0;
}