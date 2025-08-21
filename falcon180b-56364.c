//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(unsigned char key[KEY_SIZE]) {
    for (int i = 0; i < KEY_SIZE; ++i) {
        key[i] = rand() % 256;
    }
}

void encrypt(unsigned char plaintext[BLOCK_SIZE], unsigned char key[KEY_SIZE], unsigned char ciphertext[BLOCK_SIZE]) {
    for (int i = 0; i < BLOCK_SIZE; ++i) {
        ciphertext[i] = plaintext[i] ^ key[i % KEY_SIZE];
    }
}

void decrypt(unsigned char ciphertext[BLOCK_SIZE], unsigned char key[KEY_SIZE], unsigned char plaintext[BLOCK_SIZE]) {
    for (int i = 0; i < BLOCK_SIZE; ++i) {
        plaintext[i] = ciphertext[i] ^ key[i % KEY_SIZE];
    }
}

int main() {
    srand(time(NULL));

    unsigned char key[KEY_SIZE];
    generate_key(key);

    unsigned char plaintext[BLOCK_SIZE] = "Hello, world! ";
    unsigned char ciphertext[BLOCK_SIZE];

    printf("Plaintext: %s\n", plaintext);
    encrypt(plaintext, key, ciphertext);
    printf("Ciphertext: ");
    for (int i = 0; i < BLOCK_SIZE; ++i) {
        printf("%02X ", ciphertext[i]);
    }
    printf("\n");

    unsigned char plaintext2[BLOCK_SIZE];
    for (int i = 0; i < BLOCK_SIZE; ++i) {
        plaintext2[i] = ciphertext[i] ^ key[i % KEY_SIZE];
    }
    printf("Decrypted text: %s\n", plaintext2);

    return 0;
}