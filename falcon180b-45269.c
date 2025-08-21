//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KEY_LEN 16
#define BLOCK_LEN 32
#define ROUNDS 16

void generate_key(unsigned char key[KEY_LEN]) {
    for (int i = 0; i < KEY_LEN; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(unsigned char plaintext[BLOCK_LEN], unsigned char key[KEY_LEN]) {
    for (int i = 0; i < BLOCK_LEN; i++) {
        plaintext[i] ^= key[i % KEY_LEN];
    }
}

void decrypt(unsigned char ciphertext[BLOCK_LEN], unsigned char key[KEY_LEN]) {
    for (int i = 0; i < BLOCK_LEN; i++) {
        ciphertext[i] ^= key[i % KEY_LEN];
    }
}

int main() {
    unsigned char key[KEY_LEN];
    generate_key(key);

    unsigned char plaintext[BLOCK_LEN] = {0};
    unsigned char ciphertext[BLOCK_LEN] = {0};

    // Encrypt plaintext
    for (int i = 0; i < BLOCK_LEN; i++) {
        plaintext[i] = rand() % 256;
    }

    encrypt(plaintext, key);

    // Decrypt ciphertext
    decrypt(ciphertext, key);

    // Print plaintext and ciphertext
    printf("Plaintext: ");
    for (int i = 0; i < BLOCK_LEN; i++) {
        printf("%02X ", plaintext[i]);
    }
    printf("\n");

    printf("Ciphertext: ");
    for (int i = 0; i < BLOCK_LEN; i++) {
        printf("%02X ", ciphertext[i]);
    }
    printf("\n");

    return 0;
}