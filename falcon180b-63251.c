//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

void generate_key(unsigned char *key) {
    time_t now = time(NULL);
    srand(now);

    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(unsigned char *key, unsigned char *plaintext, unsigned char *ciphertext) {
    for (int i = 0; i < strlen(plaintext); i += BLOCK_SIZE) {
        int j = 0;
        unsigned char block[BLOCK_SIZE];

        for (int k = i; k < i + BLOCK_SIZE && k < strlen(plaintext); k++) {
            block[j++] = plaintext[k];
        }

        for (int k = 0; k < BLOCK_SIZE; k++) {
            ciphertext[i + k] = block[k] ^ key[k % KEY_LENGTH];
        }
    }
}

void decrypt(unsigned char *key, unsigned char *ciphertext, unsigned char *plaintext) {
    for (int i = 0; i < strlen(ciphertext); i += BLOCK_SIZE) {
        int j = 0;
        unsigned char block[BLOCK_SIZE];

        for (int k = i; k < i + BLOCK_SIZE && k < strlen(ciphertext); k++) {
            block[j++] = ciphertext[k];
        }

        for (int k = 0; k < BLOCK_SIZE; k++) {
            plaintext[i + k] = block[k] ^ key[k % KEY_LENGTH];
        }
    }

    plaintext[strlen(plaintext) - 1] = '\0';
}

int main() {
    unsigned char key[KEY_LENGTH];
    unsigned char plaintext[1000];
    unsigned char ciphertext[1000];

    generate_key(key);

    printf("Enter plaintext: ");
    fgets(plaintext, sizeof(plaintext), stdin);

    encrypt(key, plaintext, ciphertext);

    printf("Ciphertext: %s\n", ciphertext);

    decrypt(key, ciphertext, plaintext);

    printf("Plaintext: %s\n", plaintext);

    return 0;
}