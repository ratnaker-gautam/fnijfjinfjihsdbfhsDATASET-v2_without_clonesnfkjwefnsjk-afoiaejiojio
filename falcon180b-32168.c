//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(char key[KEY_SIZE]) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

void encrypt(char plaintext[BLOCK_SIZE], char key[KEY_SIZE]) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        plaintext[i] = plaintext[i] ^ key[i % KEY_SIZE];
    }
}

void decrypt(char ciphertext[BLOCK_SIZE], char key[KEY_SIZE]) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        ciphertext[i] = ciphertext[i] ^ key[i % KEY_SIZE];
    }
}

int main() {
    char plaintext[BLOCK_SIZE] = "Hello, world!";
    char ciphertext[BLOCK_SIZE];
    char key[KEY_SIZE];

    generate_key(key);

    encrypt(plaintext, key);

    printf("Encrypted message: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%c", ciphertext[i]);
    }
    printf("\n");

    decrypt(ciphertext, key);

    printf("Decrypted message: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%c", plaintext[i]);
    }
    printf("\n");

    return 0;
}