//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

typedef struct {
    unsigned char key[KEY_LENGTH];
    unsigned char iv[BLOCK_SIZE];
} encryption_params;

void generate_key(unsigned char key[KEY_LENGTH]) {
    srand(time(NULL));
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 256;
    }
}

void generate_iv(unsigned char iv[BLOCK_SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < BLOCK_SIZE; i++) {
        iv[i] = rand() % 256;
    }
}

void encrypt(unsigned char plaintext[BLOCK_SIZE], encryption_params params) {
    unsigned char ciphertext[BLOCK_SIZE];
    for (int i = 0; i < BLOCK_SIZE; i++) {
        ciphertext[i] = plaintext[i] ^ params.iv[i];
    }
    for (int i = 0; i < BLOCK_SIZE; i++) {
        plaintext[i] = ciphertext[i] ^ params.key[i % KEY_LENGTH];
    }
}

void decrypt(unsigned char ciphertext[BLOCK_SIZE], encryption_params params) {
    unsigned char plaintext[BLOCK_SIZE];
    for (int i = 0; i < BLOCK_SIZE; i++) {
        plaintext[i] = ciphertext[i] ^ params.key[i % KEY_LENGTH];
    }
    for (int i = 0; i < BLOCK_SIZE; i++) {
        ciphertext[i] = plaintext[i] ^ params.iv[i];
    }
}

int main() {
    encryption_params params;
    generate_key(params.key);
    generate_iv(params.iv);

    unsigned char plaintext[BLOCK_SIZE] = {0};
    unsigned char ciphertext[BLOCK_SIZE] = {0};

    for (int i = 0; i < BLOCK_SIZE; i++) {
        plaintext[i] = i + 1;
    }

    encrypt(plaintext, params);

    printf("Plaintext: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%d ", plaintext[i]);
    }
    printf("\n");

    printf("Ciphertext: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%d ", ciphertext[i]);
    }
    printf("\n");

    decrypt(ciphertext, params);

    printf("Decrypted plaintext: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%d ", plaintext[i]);
    }
    printf("\n");

    return 0;
}