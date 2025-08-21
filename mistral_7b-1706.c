//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 256
#define BLOCK_SIZE 64

typedef struct {
    unsigned char key[KEY_SIZE];
} Key;

void xor_strings(unsigned char *str1, unsigned char *str2, unsigned char *result, size_t size) {
    for (size_t i = 0; i < size; i++) {
        result[i] = str1[i] ^ str2[i];
    }
}

Key *generate_key(void) {
    Key *key = (Key *)malloc(sizeof(Key));
    if (key == NULL) {
        perror("Memory allocation failed");
        return NULL;
    }

    for (size_t i = 0; i < KEY_SIZE; i++) {
        key->key[i] = (unsigned char)rand() % 256;
    }

    return key;
}

void print_hex(unsigned char *data, size_t size) {
    printf("Hex dump:\n");
    for (size_t i = 0; i < size; i++) {
        printf("%.2X ", data[i]);
    }
    printf("\n");
}

void process_block(unsigned char *input, Key *key) {
    unsigned char *block = (unsigned char *)malloc(BLOCK_SIZE);
    if (block == NULL) {
        perror("Memory allocation failed");
        return;
    }

    memcpy(block, input, BLOCK_SIZE);
    xor_strings(block, key->key, block, BLOCK_SIZE);

    printf("Block before XOR:\n");
    print_hex(input, BLOCK_SIZE);
    printf("Block after XOR:\n");
    print_hex(block, BLOCK_SIZE);

    free(block);
}

int main(void) {
    srand(time(NULL));
    Key *key = generate_key();

    unsigned char input[] = "This is a secret message!";
    unsigned char encrypted[BLOCK_SIZE];

    printf("Input:\n");
    print_hex(input, sizeof(input));

    size_t input_len = sizeof(input);

    size_t num_blocks = input_len / BLOCK_SIZE;

    for (size_t i = 0; i < num_blocks; i++) {
        size_t block_len = (input_len - (i * BLOCK_SIZE)) < BLOCK_SIZE ? (input_len - (i * BLOCK_SIZE)) : BLOCK_SIZE;
        process_block(input + (i * BLOCK_SIZE), key);
        memcpy(encrypted + (i * BLOCK_SIZE), input + (i * BLOCK_SIZE), block_len);
    }

    printf("Encrypted:\n");
    print_hex(encrypted, sizeof(encrypted));

    free(key);

    return 0;
}