//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(unsigned char key[KEY_SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(unsigned char plaintext[BLOCK_SIZE], unsigned char key[KEY_SIZE], unsigned char ciphertext[BLOCK_SIZE]) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        ciphertext[i] = plaintext[i] ^ key[i];
    }
}

void decrypt(unsigned char ciphertext[BLOCK_SIZE], unsigned char key[KEY_SIZE], unsigned char plaintext[BLOCK_SIZE]) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        plaintext[i] = ciphertext[i] ^ key[i];
    }
}

int main() {
    unsigned char key[KEY_SIZE];
    unsigned char plaintext[BLOCK_SIZE] = { 0x41, 0x42, 0x43, 0x44 };
    unsigned char ciphertext[BLOCK_SIZE];

    // Generate a random key
    generate_key(key);

    // Encrypt the plaintext
    encrypt(plaintext, key, ciphertext);

    // Print the ciphertext
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02X ", ciphertext[i]);
    }
    printf("\n");

    // Decrypt the ciphertext
    decrypt(ciphertext, key, plaintext);

    // Print the decrypted plaintext
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%c ", plaintext[i]);
    }
    printf("\n");

    return 0;
}