//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define HASH_LENGTH 32
#define BLOCK_SIZE 64

typedef struct {
    char message[BLOCK_SIZE];
    int message_length;
    char hash[HASH_LENGTH];
} block_t;

void hash_block(block_t *block) {
    char *message = block->message;
    int message_length = block->message_length;
    char *hash = block->hash;
    int i, j;

    for (i = 0; i < message_length; i++) {
        hash[i] = message[i];
    }

    for (i = message_length; i < HASH_LENGTH; i++) {
        hash[i] = 0x00;
    }

    for (i = 0; i < HASH_LENGTH; i++) {
        for (j = 0; j < message_length; j++) {
            hash[i] ^= message[j] ^ (hash[i] >> 5) ^ (hash[i] << 2);
        }
    }

    for (i = 0; i < HASH_LENGTH; i++) {
        hash[i] += (i + 1) * ((hash[i] >> 4) & 0x0F);
    }
}

void hash_message(char *message, int message_length, char *hash) {
    int i, j;
    block_t block;

    for (i = 0; i < message_length; i += BLOCK_SIZE) {
        block.message_length = BLOCK_SIZE;
        if (i + BLOCK_SIZE > message_length) {
            block.message_length = message_length - i;
        }

        strncpy(block.message, message + i, BLOCK_SIZE);
        hash_block(&block);

        for (j = 0; j < HASH_LENGTH; j++) {
            hash[j] ^= block.hash[j];
        }
    }
}

int main() {
    char message[] = "Hello, world!";
    int message_length = strlen(message);
    char hash[HASH_LENGTH];

    hash_message(message, message_length, hash);

    printf("Message: %s\n", message);
    printf("Hash: ");
    for (int i = 0; i < HASH_LENGTH; i++) {
        printf("%02X", hash[i]);
    }
    printf("\n");

    return 0;
}