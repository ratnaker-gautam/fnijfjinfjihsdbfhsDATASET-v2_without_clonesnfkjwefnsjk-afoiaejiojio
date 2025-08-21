//Falcon2-11B DATASET v1.0 Category: Modern Encryption ; Style: configurable
#include <stdio.h>
#include <string.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 16

void encrypt(unsigned char *plain, unsigned char *key, unsigned char *cipher) {
    int i, j;

    for (i = 0; i < BLOCK_SIZE; i++) {
        cipher[i] = plain[i] ^ key[i % KEY_SIZE];
    }
}

void decrypt(unsigned char *cipher, unsigned char *key, unsigned char *plain) {
    int i, j;

    for (i = 0; i < BLOCK_SIZE; i++) {
        plain[i] = cipher[i] ^ key[i % KEY_SIZE];
    }
}

int main() {
    unsigned char plain[BLOCK_SIZE], cipher[BLOCK_SIZE];
    unsigned char key[KEY_SIZE];
    int i;

    printf("Enter plaintext: ");
    fgets(plain, BLOCK_SIZE, stdin);

    printf("Enter key: ");
    fgets(key, KEY_SIZE, stdin);

    for (i = 0; i < BLOCK_SIZE; i++) {
        plain[i] = key[i % KEY_SIZE];
    }

    encrypt(plain, key, cipher);

    printf("Ciphertext: ");
    for (i = 0; i < BLOCK_SIZE; i++) {
        printf("%02X ", cipher[i]);
    }
    printf("\n");

    decrypt(cipher, key, plain);

    printf("Decrypted plaintext: ");
    for (i = 0; i < BLOCK_SIZE; i++) {
        printf("%02X ", plain[i]);
    }
    printf("\n");

    return 0;
}