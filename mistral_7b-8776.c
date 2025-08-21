//MISTRAL-7B DATASET v1.0 Category: Cryptographic hash function ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include <time.h>

#define ROUNDS 10
#define W 32
#define SBOX_SIZE 256
#define KEY 0xDEADBEEF

typedef struct {
    uint8_t data[W];
} hash_t;

void sbox_transform(uint8_t *state) {
    uint8_t sbox[SBOX_SIZE];
    int i, j;

    for (i = 0; i < SBOX_SIZE; i++) {
        sbox[i] = i;
    }

    for (i = 0; i < ROUNDS; i++) {
        for (j = 0; j < 256; j++) {
            int temp = pow(2, fabs(sin(M_PI * j / 255.0))) + j;
            uint8_t swap_index = sbox[j];
            sbox[j] = sbox[temp];
            sbox[temp] = swap_index;
        }

        for (int k = 0; k < W; k++) {
            state[k] = sbox[(state[k] + KEY) % SBOX_SIZE];
        }
    }
}

void compress(uint8_t *state) {
    uint8_t temp[W];
    int i, j;

    for (i = 0; i < W / 2; i++) {
        temp[i] = state[i] ^ state[i + W / 2];
        temp[i + W / 2] = state[i] ^ state[i + W / 2];
    }

    for (i = 0; i < W; i++) {
        state[i] = temp[i];
    }

    for (i = 0; i < ROUNDS; i++) {
        for (j = 0; j < W; j++) {
            int a = (j + 1) % W;
            int b = (j + W / 2) % W;
            int c = (j + W) % W;
            int d = (j + W / 2 + W) % W;

            state[j] = state[j] ^ (state[a] << 1) ^ (state[b] >> 7) ^ state[c] ^ state[d];
        }
    }
}

void rainbow_hash(uint8_t *input, uint8_t *output) {
    hash_t h = {0};
    memcpy(h.data, input, W);

    for (int i = 0; i < 3; i++) {
        sbox_transform(h.data);
        compress(h.data);
    }

    memcpy(output, h.data, W);
}

int main() {
    clock_t start = clock();
    uint8_t input[W] = {0};
    uint8_t output[W] = {0};

    printf("Enter data to hash: ");
    scanf("%s", (char *)input, W);

    rainbow_hash(input, output);

    printf("Hash: ");
    for (int i = 0; i < W; i++) {
        printf("%02x", output[i]);
    }

    printf("\nTime taken: %.12fs\n", (float)(clock() - start) / CLOCKS_PER_SEC);

    return 0;
}