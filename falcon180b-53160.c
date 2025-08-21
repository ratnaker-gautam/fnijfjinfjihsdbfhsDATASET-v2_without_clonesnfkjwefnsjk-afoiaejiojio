//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 32
#define MAX_BLOCK_SIZE 8
#define MAX_ROUNDS 10

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    int rounds;
} cipher_t;

void generate_key(cipher_t* cipher, int key_length) {
    for (int i = 0; i < key_length; i++) {
        cipher->key[i] = rand() % 256;
    }
    cipher->key_length = key_length;
}

void encrypt_block(cipher_t* cipher, unsigned char* block, int block_size) {
    for (int i = 0; i < block_size; i++) {
        block[i] ^= cipher->key[i % cipher->key_length];
    }
}

void decrypt_block(cipher_t* cipher, unsigned char* block, int block_size) {
    for (int i = 0; i < block_size; i++) {
        block[i] ^= cipher->key[i % cipher->key_length];
    }
}

int main() {
    cipher_t cipher;
    generate_key(&cipher, MAX_KEY_LENGTH);

    char message[MAX_BLOCK_SIZE * 2];
    printf("Enter message: ");
    scanf("%s", message);

    int message_length = strlen(message);
    int num_blocks = message_length / MAX_BLOCK_SIZE;
    if (message_length % MAX_BLOCK_SIZE!= 0) {
        num_blocks++;
    }

    unsigned char* blocks = malloc(num_blocks * MAX_BLOCK_SIZE);
    int i = 0;
    for (int j = 0; j < num_blocks; j++) {
        int block_size = MAX_BLOCK_SIZE;
        if (j == num_blocks - 1) {
            block_size = message_length % MAX_BLOCK_SIZE;
        }
        memcpy(blocks + i * MAX_BLOCK_SIZE, message + j * MAX_BLOCK_SIZE, block_size);
        i++;
    }

    encrypt_block(&cipher, blocks, num_blocks * MAX_BLOCK_SIZE);

    printf("Encrypted message: ");
    for (int j = 0; j < num_blocks; j++) {
        for (int k = 0; k < MAX_BLOCK_SIZE; k++) {
            printf("%02X ", blocks[j * MAX_BLOCK_SIZE + k]);
        }
        printf("\n");
    }

    decrypt_block(&cipher, blocks, num_blocks * MAX_BLOCK_SIZE);

    printf("Decrypted message: ");
    for (int j = 0; j < num_blocks; j++) {
        for (int k = 0; k < MAX_BLOCK_SIZE; k++) {
            printf("%c", blocks[j * MAX_BLOCK_SIZE + k]);
        }
        printf("\n");
    }

    free(blocks);
    return 0;
}