//Falcon2-11B DATASET v1.0 Category: Modern Encryption ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 16
#define KEY_SIZE 32

void encrypt(unsigned char *input, unsigned char *output, unsigned char *key) {
    unsigned char round_key[KEY_SIZE];
    int i;

    for (i = 0; i < KEY_SIZE; i++) {
        round_key[i] = key[i];
    }

    for (i = 0; i < BLOCK_SIZE; i++) {
        unsigned char temp[BLOCK_SIZE];
        int j;

        for (j = 0; j < BLOCK_SIZE; j++) {
            temp[j] = input[j];
        }

        for (j = 0; j < BLOCK_SIZE; j++) {
            temp[j] ^= round_key[j % KEY_SIZE];
        }

        for (j = 0; j < BLOCK_SIZE; j++) {
            output[j] = temp[j];
        }

        for (j = 0; j < BLOCK_SIZE; j++) {
            round_key[j] = round_key[j + 1];
        }
    }
}

void decrypt(unsigned char *input, unsigned char *output, unsigned char *key) {
    encrypt(input, output, key);
}

int main() {
    unsigned char input[BLOCK_SIZE];
    unsigned char output[BLOCK_SIZE];
    unsigned char key[KEY_SIZE];

    printf("Enter input: ");
    fgets(input, sizeof(input), stdin);

    printf("Enter key: ");
    fgets(key, sizeof(key), stdin);

    printf("Encrypting...\n");
    encrypt(input, output, key);

    printf("Decrypting...\n");
    decrypt(output, input, key);

    printf("Output: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02x", output[i]);
    }
    printf("\n");

    return 0;
}