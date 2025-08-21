//GEMINI-pro DATASET v1.0 Category: Cryptographic hash function ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define BLOCK_SIZE 512
#define HASH_SIZE 256

unsigned char *hash(void *data, size_t data_len, void *hash_val, size_t hash_len) {
    unsigned char *h = malloc(hash_len);
    if (h == NULL) {
        return NULL;
    }
    memcpy(h, hash_val, hash_len);
    for (size_t i = 0; i < data_len; i += BLOCK_SIZE) {
        unsigned char *block = malloc(BLOCK_SIZE);
        if (block == NULL) {
            free(h);
            return NULL;
        }
        memcpy(block, data + i, BLOCK_SIZE);
        for (size_t j = 0; j < BLOCK_SIZE; j += 8) {
            unsigned char *chunk = malloc(8);
            if (chunk == NULL) {
                free(block);
                free(h);
                return NULL;
            }
            memcpy(chunk, block + j, 8);
            for (size_t k = 0; k < 8; k += 2) {
                unsigned char *byte1 = malloc(1);
                if (byte1 == NULL) {
                    free(chunk);
                    free(block);
                    free(h);
                    return NULL;
                }
                memcpy(byte1, chunk + k, 1);
                for (size_t l = 0; l < 1; l += 1) {
                    unsigned char *bit1 = malloc(1);
                    if (bit1 == NULL) {
                        free(byte1);
                        free(chunk);
                        free(block);
                        free(h);
                        return NULL;
                    }
                    memcpy(bit1, byte1 + l, 1);
                    for (size_t m = 0; m < 1; m++) {
                        *h ^= *bit1;
                        free(bit1);
                    }
                }
                free(byte1);
            }
            free(chunk);
        }
        free(block);
    }
    return h;
}

int main() {
    char *data = "Hello, world!";
    size_t data_len = strlen(data);
    unsigned char hash_val[HASH_SIZE];
    unsigned char *h = hash(data, data_len, hash_val, HASH_SIZE);
    if (h == NULL) {
        return 1;
    }
    for (size_t i = 0; i < HASH_SIZE; i++) {
        printf("%02x", h[i]);
    }
    printf("\n");
    free(h);
    return 0;
}