//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: post-apocalyptic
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
        ciphertext[i] = plaintext[i] ^ key[i % KEY_SIZE];
    }
}

void decrypt(unsigned char ciphertext[BLOCK_SIZE], unsigned char key[KEY_SIZE], unsigned char plaintext[BLOCK_SIZE]) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        plaintext[i] = ciphertext[i] ^ key[i % KEY_SIZE];
    }
}

int main() {
    unsigned char key[KEY_SIZE];
    unsigned char plaintext[BLOCK_SIZE] = { 0xde, 0xad, 0xbe, 0xef, 0xba, 0x5e, 0x2f, 0x6d };
    unsigned char ciphertext[BLOCK_SIZE];
    unsigned char decrypted_text[BLOCK_SIZE];

    generate_key(key);
    encrypt(plaintext, key, ciphertext);
    decrypt(ciphertext, key, decrypted_text);

    printf("Plaintext: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02x ", plaintext[i]);
    }
    printf("\n");

    printf("Key: ");
    for (int i = 0; i < KEY_SIZE; i++) {
        printf("%02x ", key[i]);
    }
    printf("\n");

    printf("Ciphertext: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02x ", ciphertext[i]);
    }
    printf("\n");

    printf("Decrypted text: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02x ", decrypted_text[i]);
    }
    printf("\n");

    return 0;
}