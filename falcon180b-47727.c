//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define BLOCK_SIZE 8
#define KEY_SIZE 16

struct block {
    char data[BLOCK_SIZE];
};

struct key {
    char data[KEY_SIZE];
};

void generate_key(struct key *key) {
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        key->data[i] = rand() % 256;
    }
}

void xor_block(struct block *block, struct key *key) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        block->data[i] ^= key->data[i % KEY_SIZE];
    }
}

void encrypt(char *input, struct key *key, char *output) {
    int input_len = strlen(input);
    int num_blocks = input_len / BLOCK_SIZE;

    struct block input_block, output_block;
    for (int i = 0; i < num_blocks; i++) {
        strncpy(input_block.data, input + i * BLOCK_SIZE, BLOCK_SIZE);
        xor_block(&input_block, key);
        strncpy(output_block.data, input_block.data, BLOCK_SIZE);
        strcat(output, output_block.data);
    }
}

void decrypt(char *input, struct key *key, char *output) {
    int input_len = strlen(input);
    int num_blocks = input_len / BLOCK_SIZE;

    struct block input_block, output_block;
    for (int i = 0; i < num_blocks; i++) {
        strncpy(input_block.data, input + i * BLOCK_SIZE, BLOCK_SIZE);
        xor_block(&input_block, key);
        strncpy(output_block.data, input_block.data, BLOCK_SIZE);
        strcat(output, output_block.data);
    }
}

int main() {
    char input[1000], output[1000];
    struct key key;

    generate_key(&key);

    printf("Enter message to encrypt: ");
    scanf("%s", input);

    encrypt(input, &key, output);

    printf("Encrypted message: %s\n", output);

    strcpy(input, output);

    decrypt(input, &key, output);

    printf("Decrypted message: %s\n", output);

    return 0;
}