//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(unsigned char key[KEY_SIZE]);
void encrypt(unsigned char plaintext[BLOCK_SIZE],
             unsigned char key[KEY_SIZE],
             unsigned char ciphertext[BLOCK_SIZE]);
void decrypt(unsigned char ciphertext[BLOCK_SIZE],
             unsigned char key[KEY_SIZE],
             unsigned char plaintext[BLOCK_SIZE]);

int main(int argc, char *argv[]) {
    unsigned char key[KEY_SIZE];
    unsigned char plaintext[BLOCK_SIZE] = {0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48};
    unsigned char ciphertext[BLOCK_SIZE];

    srand(time(NULL));
    generate_key(key);

    printf("Key: ");
    for (int i = 0; i < KEY_SIZE; i++) {
        printf("%02X ", key[i]);
    }
    printf("\n");

    printf("Plaintext: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02X ", plaintext[i]);
    }
    printf("\n");

    encrypt(plaintext, key, ciphertext);

    printf("Ciphertext: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02X ", ciphertext[i]);
    }
    printf("\n");

    decrypt(ciphertext, key, plaintext);

    printf("Decrypted plaintext: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%c", plaintext[i]);
    }
    printf("\n");

    return 0;
}

void generate_key(unsigned char key[KEY_SIZE]) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(unsigned char plaintext[BLOCK_SIZE],
             unsigned char key[KEY_SIZE],
             unsigned char ciphertext[BLOCK_SIZE]) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        ciphertext[i] = plaintext[i] ^ key[i];
    }
}

void decrypt(unsigned char ciphertext[BLOCK_SIZE],
             unsigned char key[KEY_SIZE],
             unsigned char plaintext[BLOCK_SIZE]) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        plaintext[i] = ciphertext[i] ^ key[i];
    }
}