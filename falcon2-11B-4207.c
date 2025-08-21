//Falcon2-11B DATASET v1.0 Category: Cryptographic hash function ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 64
#define HASH_SIZE 32

void hash_block(const char *block, char *hash) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        char c = block[i];
        int index = c % HASH_SIZE;
        hash[index] = (hash[index] + c) % 256;
    }
}

char* hash_string(const char *str) {
    char hash[HASH_SIZE];
    int length = strlen(str);
    if (length % BLOCK_SIZE!= 0) {
        printf("String length should be a multiple of %d\n", BLOCK_SIZE);
        return NULL;
    }

    char *block = (char *)malloc(BLOCK_SIZE);
    if (block == NULL) {
        printf("Memory allocation failed\n");
        return NULL;
    }

    for (int i = 0; i < length / BLOCK_SIZE; i++) {
        int start = i * BLOCK_SIZE;
        int end = (i + 1) * BLOCK_SIZE;
        memcpy(block, &str[start], end - start);
        hash_block(block, hash);
        free(block);
    }

    return hash;
}

int main() {
    char *str = "Hello, World!";
    char *hash = hash_string(str);
    if (hash!= NULL) {
        printf("Hash: %s\n", hash);
        free(hash);
    } else {
        printf("Error: Failed to generate hash\n");
    }
    return 0;
}