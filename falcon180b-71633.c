//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(unsigned char key[KEY_SIZE]) {
    time_t t;
    time(&t);
    srand(t);

    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(unsigned char input[BLOCK_SIZE], unsigned char key[KEY_SIZE], unsigned char output[BLOCK_SIZE]) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        output[i] = input[i] ^ key[i % KEY_SIZE];
    }
}

void decrypt(unsigned char input[BLOCK_SIZE], unsigned char key[KEY_SIZE], unsigned char output[BLOCK_SIZE]) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        output[i] = input[i] ^ key[i % KEY_SIZE];
    }
}

int main() {
    unsigned char key[KEY_SIZE];
    generate_key(key);

    unsigned char input[BLOCK_SIZE] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77};
    unsigned char output[BLOCK_SIZE];

    printf("Input:\t");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02X ", input[i]);
    }
    printf("\n");

    encrypt(input, key, output);

    printf("Encrypted:\t");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");

    decrypt(output, key, input);

    printf("Decrypted:\t");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02X ", input[i]);
    }
    printf("\n");

    return 0;
}