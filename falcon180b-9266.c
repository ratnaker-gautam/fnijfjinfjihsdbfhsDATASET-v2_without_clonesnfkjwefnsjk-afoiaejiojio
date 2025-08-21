//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8
#define ROUNDS 10

void generate_key(char *key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt_block(char *block, char *key) {
    char state[BLOCK_SIZE];
    memcpy(state, block, BLOCK_SIZE);

    for (int i = 0; i < ROUNDS; i++) {
        for (int j = 0; j < BLOCK_SIZE; j++) {
            state[j] ^= key[i * BLOCK_SIZE + j];
        }
    }

    memcpy(block, state, BLOCK_SIZE);
}

void decrypt_block(char *block, char *key) {
    char state[BLOCK_SIZE];
    memcpy(state, block, BLOCK_SIZE);

    for (int i = ROUNDS - 1; i >= 0; i--) {
        for (int j = 0; j < BLOCK_SIZE; j++) {
            state[j] ^= key[i * BLOCK_SIZE + j];
        }
    }

    memcpy(block, state, BLOCK_SIZE);
}

void encrypt_file(FILE *input, FILE *output, char *key) {
    char block[BLOCK_SIZE];
    while (fread(block, BLOCK_SIZE, 1, input) == 1) {
        encrypt_block(block, key);
        fwrite(block, BLOCK_SIZE, 1, output);
    }
}

void decrypt_file(FILE *input, FILE *output, char *key) {
    char block[BLOCK_SIZE];
    while (fread(block, BLOCK_SIZE, 1, input) == 1) {
        decrypt_block(block, key);
        fwrite(block, BLOCK_SIZE, 1, output);
    }
}

int main() {
    char key[KEY_SIZE];
    generate_key(key);

    FILE *input = fopen("input.txt", "rb");
    FILE *output = fopen("output.txt", "wb");

    if (input == NULL || output == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    encrypt_file(input, output, key);
    fclose(input);
    fclose(output);

    input = fopen("output.txt", "rb");
    output = fopen("decrypted.txt", "wb");

    if (input == NULL || output == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    decrypt_file(input, output, key);
    fclose(input);
    fclose(output);

    return 0;
}