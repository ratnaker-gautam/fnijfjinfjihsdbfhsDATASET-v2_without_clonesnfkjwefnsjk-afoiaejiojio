//Code Llama-13B DATASET v1.0 Category: Modern Encryption ; Style: satisfied
/*
 * A simple Modern Encryption program in C
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#define BLOCK_SIZE 16
#define KEY_SIZE 16

uint8_t key[KEY_SIZE];
uint8_t plaintext[BLOCK_SIZE];
uint8_t ciphertext[BLOCK_SIZE];

void generate_key() {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(uint8_t* plaintext, uint8_t* key) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        ciphertext[i] = plaintext[i] ^ key[i % KEY_SIZE];
    }
}

void decrypt(uint8_t* ciphertext, uint8_t* key) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        plaintext[i] = ciphertext[i] ^ key[i % KEY_SIZE];
    }
}

int main() {
    srand(time(NULL));
    generate_key();
    printf("Plaintext: ");
    fgets(plaintext, BLOCK_SIZE, stdin);
    encrypt(plaintext, key);
    printf("Ciphertext: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02x", ciphertext[i]);
    }
    printf("\n");
    decrypt(ciphertext, key);
    printf("Decrypted plaintext: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%c", plaintext[i]);
    }
    printf("\n");
    return 0;
}