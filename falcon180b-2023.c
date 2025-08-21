//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define HASH_SIZE 32

void sha256(char *message, char *hash)
{
    unsigned long long bitlen = strlen(message) * 8;
    unsigned long long len = bitlen / 512 + ((bitlen % 512)? 1 : 0);
    unsigned char block[64];
    int i, j;

    for (i = 0; i < len; i++) {
        for (j = 0; j < 16; j++) {
            block[j] = (i * 16 + j) < bitlen? message[i * 16 + j] : 0;
        }
        sha256_process_block(block, hash);
    }
}

void sha256_process_block(unsigned char *block, char *hash)
{
    unsigned int state[8];
    unsigned int temp;
    int i;

    for (i = 0; i < 8; i++) {
        state[i] = ((unsigned int*)hash)[i];
    }

    for (i = 16; i < 64; i++) {
        temp = block[i - 16] ^ block[i - 9] ^ block[i - 2] ^ block[i - 1];
        block[i] = temp;
    }

    for (i = 0; i < 64; i++) {
        temp = (block[i] << 1) ^ ((block[i] >> 7) & 0x9E3779B9);
        block[i] = temp;
    }

    for (i = 0; i < 8; i++) {
        state[i] += block[i * 8];
    }

    for (i = 16; i < 64; i++) {
        temp = (block[i - 15] << 1) ^ ((block[i - 15] >> 7) & 0x9E3779B9);
        block[i] = temp;
    }

    for (i = 0; i < 8; i++) {
        state[i] += block[i * 8 + 7];
    }

    for (i = 0; i < 8; i++) {
        ((unsigned int*)hash)[i] = state[i];
    }
}

int main()
{
    char message[1000] = "Hello, World!";
    char hash[HASH_SIZE];

    sha256(message, hash);

    printf("Original message: %s\n", message);
    printf("SHA-256 hash: ");
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02X", hash[i]);
    }
    printf("\n");

    return 0;
}