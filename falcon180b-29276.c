//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8
#define ROUNDS 10

void generate_key(char *key) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(char *key, char *plaintext, char *ciphertext) {
    int i, j;
    for (i = 0; i < strlen(plaintext); i += BLOCK_SIZE) {
        char block[BLOCK_SIZE];
        strncpy(block, plaintext + i, BLOCK_SIZE);
        for (j = 0; j < BLOCK_SIZE; j++) {
            block[j] ^= key[j % KEY_SIZE];
        }
        strcat(ciphertext, block);
    }
}

void decrypt(char *key, char *ciphertext, char *plaintext) {
    int i, j;
    for (i = 0; i < strlen(ciphertext); i += BLOCK_SIZE) {
        char block[BLOCK_SIZE];
        strncpy(block, ciphertext + i, BLOCK_SIZE);
        for (j = 0; j < BLOCK_SIZE; j++) {
            block[j] ^= key[j % KEY_SIZE];
        }
        strcat(plaintext, block);
    }
}

int main() {
    char key[KEY_SIZE];
    generate_key(key);

    char plaintext[100] = "This is a secret message!";
    char ciphertext[100];
    encrypt(key, plaintext, ciphertext);

    printf("Plaintext: %s\n", plaintext);
    printf("Ciphertext: %s\n", ciphertext);

    char decrypted[100];
    decrypt(key, ciphertext, decrypted);

    printf("Decrypted message: %s\n", decrypted);

    return 0;
}