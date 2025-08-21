//GEMINI-pro DATASET v1.0 Category: Encryption ; Style: dynamic
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 32
#define BLOCK_SIZE 16

typedef struct _key {
    unsigned char key[KEY_SIZE];
} key;

typedef struct _block {
    unsigned char block[BLOCK_SIZE];
} block;

key* key_new() {
    key* k = malloc(sizeof(key));
    if (k == NULL) {
        return NULL;
    }
    memset(k->key, 0, KEY_SIZE);
    return k;
}

void key_free(key* k) {
    if (k != NULL) {
        free(k);
    }
}

block* block_new() {
    block* b = malloc(sizeof(block));
    if (b == NULL) {
        return NULL;
    }
    memset(b->block, 0, BLOCK_SIZE);
    return b;
}

void block_free(block* b) {
    if (b != NULL) {
        free(b);
    }
}

int key_set(key* k, const unsigned char* key, size_t key_size) {
    if (k == NULL || key == NULL || key_size != KEY_SIZE) {
        return -1;
    }
    memcpy(k->key, key, KEY_SIZE);
    return 0;
}

int block_set(block* b, const unsigned char* block, size_t block_size) {
    if (b == NULL || block == NULL || block_size != BLOCK_SIZE) {
        return -1;
    }
    memcpy(b->block, block, BLOCK_SIZE);
    return 0;
}

int encrypt(block* b, const key* k) {
    if (b == NULL || k == NULL) {
        return -1;
    }
    unsigned char tmp[BLOCK_SIZE];
    for (int i = 0; i < BLOCK_SIZE; i++) {
        tmp[i] = b->block[i] ^ k->key[i];
    }
    memcpy(b->block, tmp, BLOCK_SIZE);
    return 0;
}

int decrypt(block* b, const key* k) {
    return encrypt(b, k);
}

int main() {
    key* k = key_new();
    block* b = block_new();

    const unsigned char* key = "This is a key!";
    const unsigned char* block_data = "This is a block of data!";

    key_set(k, key, strlen(key));
    block_set(b, block_data, strlen(block_data));

    encrypt(b, k);

    printf("Encrypted data: %s\n", b->block);

    decrypt(b, k);

    printf("Decrypted data: %s\n", b->block);

    key_free(k);
    block_free(b);

    return 0;
}