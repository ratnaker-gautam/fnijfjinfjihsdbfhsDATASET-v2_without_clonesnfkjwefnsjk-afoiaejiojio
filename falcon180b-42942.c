//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 64

void generate_key(char *key) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(char *key, char *input, char *output) {
    int i, j;
    char buffer[BLOCK_SIZE];
    int index = 0;
    for (i = 0; i < strlen(input); i++) {
        if (index == BLOCK_SIZE) {
            encrypt_block(key, buffer, output);
            memset(buffer, 0, BLOCK_SIZE);
            index = 0;
        }
        buffer[index++] = input[i];
    }
    encrypt_block(key, buffer, output);
    output[strlen(output) - 1] = 0;
}

void decrypt(char *key, char *input, char *output) {
    int i, j;
    char buffer[BLOCK_SIZE];
    int index = 0;
    for (i = 0; i < strlen(input); i++) {
        if (index == BLOCK_SIZE) {
            decrypt_block(key, buffer, output);
            memset(buffer, 0, BLOCK_SIZE);
            index = 0;
        }
        buffer[index++] = input[i];
    }
    decrypt_block(key, buffer, output);
    output[strlen(output) - 1] = 0;
}

void encrypt_block(char *key, char *input, char *output) {
    int i, j;
    char temp[BLOCK_SIZE];
    for (i = 0; i < BLOCK_SIZE; i++) {
        temp[i] = input[i];
    }
    for (i = 0; i < BLOCK_SIZE; i++) {
        output[i] = temp[i] ^ key[i % KEY_SIZE];
    }
}

void decrypt_block(char *key, char *input, char *output) {
    int i, j;
    char temp[BLOCK_SIZE];
    for (i = 0; i < BLOCK_SIZE; i++) {
        temp[i] = input[i];
    }
    for (i = 0; i < BLOCK_SIZE; i++) {
        output[i] = temp[i] ^ key[i % KEY_SIZE];
    }
}

int main() {
    char key[KEY_SIZE];
    char input[BLOCK_SIZE];
    char output[BLOCK_SIZE];

    generate_key(key);

    printf("Enter input message: ");
    scanf("%s", input);

    encrypt(key, input, output);
    printf("Encrypted message: %s\n", output);

    decrypt(key, output, input);
    printf("Decrypted message: %s\n", input);

    return 0;
}