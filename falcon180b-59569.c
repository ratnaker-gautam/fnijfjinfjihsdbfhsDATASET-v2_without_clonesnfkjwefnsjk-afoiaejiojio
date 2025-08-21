//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_DIGEST_LENGTH 32
#define HASH_BLOCK_SIZE 64

typedef struct {
    unsigned char state[HASH_DIGEST_LENGTH];
    int state_size;
    int bytes_read;
} hash_t;

void hash_init(hash_t *hash) {
    memset(hash->state, 0, HASH_DIGEST_LENGTH);
    hash->state_size = 0;
    hash->bytes_read = 0;
}

void hash_update(hash_t *hash, const unsigned char *data, int len) {
    while (len > 0) {
        if (hash->state_size == HASH_DIGEST_LENGTH) {
            hash_final(hash);
        }
        int chunk_size = HASH_BLOCK_SIZE - hash->state_size % HASH_BLOCK_SIZE;
        if (chunk_size > len) {
            chunk_size = len;
        }
        memcpy(hash->state + hash->state_size, data, chunk_size);
        hash->state_size += chunk_size;
        data += chunk_size;
        len -= chunk_size;
    }
}

void hash_final(hash_t *hash) {
    unsigned char padding[HASH_BLOCK_SIZE] = {0};
    padding[HASH_BLOCK_SIZE - 1] = 0x80;
    hash_update(hash, padding, HASH_BLOCK_SIZE);
    unsigned char digest[HASH_DIGEST_LENGTH];
    for (int i = 0; i < HASH_DIGEST_LENGTH; i++) {
        sprintf(&digest[i * 2], "%02x", hash->state[i]);
    }
    printf("Hash digest: %s\n", digest);
}

int main() {
    char input[100];
    printf("Enter input string: ");
    scanf("%s", input);
    hash_t hash;
    hash_init(&hash);
    hash_update(&hash, (unsigned char *)input, strlen(input));
    hash_final(&hash);
    return 0;
}