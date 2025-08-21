//Falcon-180B DATASET v1.0 Category: Encryption ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define BLOCK_SIZE 8
#define KEY_SIZE 16

void generate_key(unsigned char *key, int key_size) {
    for (int i = 0; i < key_size; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt_block(unsigned char *block, unsigned char *key) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        block[i] = block[i] ^ key[i % KEY_SIZE];
    }
}

void decrypt_block(unsigned char *block, unsigned char *key) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        block[i] = block[i] ^ key[i % KEY_SIZE];
    }
}

int main() {
    unsigned char key[KEY_SIZE];
    generate_key(key, KEY_SIZE);

    unsigned char plaintext[BLOCK_SIZE];
    for (int i = 0; i < BLOCK_SIZE; i++) {
        plaintext[i] = rand() % 256;
    }

    unsigned char ciphertext[BLOCK_SIZE];
    encrypt_block(plaintext, key);
    printf("Encrypted block: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02X ", ciphertext[i]);
    }
    printf("\n");

    decrypt_block(ciphertext, key);
    printf("Decrypted block: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02X ", plaintext[i]);
    }
    printf("\n");

    return 0;
}