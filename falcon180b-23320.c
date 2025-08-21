//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <sys/types.h>

#define HASH_LEN 32
#define BLOCK_LEN 64
#define ROUNDS 10

typedef struct {
    unsigned char data[HASH_LEN];
    int len;
} hash_t;

void hash_init(hash_t *hash) {
    hash->len = 0;
    memset(hash->data, 0, HASH_LEN);
}

void hash_update(hash_t *hash, const void *data, int len) {
    hash->len += len;
    while (hash->len >= BLOCK_LEN) {
        hash_process_block(hash);
    }
    memcpy(hash->data + hash->len, data, len);
}

void hash_final(hash_t *hash) {
    int padding = BLOCK_LEN - (hash->len % BLOCK_LEN);
    memset(hash->data + hash->len, padding, padding);
    hash_process_block(hash);
}

void hash_process_block(hash_t *hash) {
    unsigned char block[BLOCK_LEN];
    memcpy(block, hash->data + hash->len - BLOCK_LEN, BLOCK_LEN);
    int i;
    for (i = 0; i < ROUNDS; i++) {
        hash_t temp_hash;
        hash_init(&temp_hash);
        hash_update(&temp_hash, hash->data, hash->len - BLOCK_LEN);
        hash_update(&temp_hash, block, BLOCK_LEN);
        memcpy(hash->data + (i * BLOCK_LEN), temp_hash.data, HASH_LEN);
    }
    hash->len -= BLOCK_LEN;
}

int main() {
    FILE *file;
    hash_t hash;
    char filename[100];
    printf("Enter the filename: ");
    scanf("%s", filename);
    file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }
    hash_init(&hash);
    while ((fread(hash.data + hash.len, 1, BLOCK_LEN - hash.len, file)) > 0) {
        hash_update(&hash, hash.data + hash.len, BLOCK_LEN - hash.len);
    }
    hash_final(&hash);
    printf("Hash: ");
    for (int i = 0; i < HASH_LEN; i++) {
        printf("%02x", hash.data[i]);
    }
    printf("\n");
    fclose(file);
    return 0;
}