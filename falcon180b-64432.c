//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

void generate_key(unsigned char *key) {
    time_t t;
    time(&t);
    srand(t);

    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(unsigned char *plaintext, unsigned char *key, unsigned char *ciphertext) {
    int j = 0;

    for (int i = 0; i < strlen(plaintext); i += BLOCK_SIZE) {
        unsigned char block[BLOCK_SIZE];
        strncpy(block, plaintext + i, BLOCK_SIZE);

        for (int k = 0; k < BLOCK_SIZE; k++) {
            block[k] ^= key[j];
            j = (j + 1) % KEY_LENGTH;
        }

        strncpy(ciphertext + i, block, BLOCK_SIZE);
    }
}

void decrypt(unsigned char *ciphertext, unsigned char *key, unsigned char *plaintext) {
    int j = 0;

    for (int i = 0; i < strlen(ciphertext); i += BLOCK_SIZE) {
        unsigned char block[BLOCK_SIZE];
        strncpy(block, ciphertext + i, BLOCK_SIZE);

        for (int k = 0; k < BLOCK_SIZE; k++) {
            block[k] ^= key[j];
            j = (j + 1) % KEY_LENGTH;
        }

        strncpy(plaintext + i, block, BLOCK_SIZE);
    }
}

int main() {
    unsigned char key[KEY_LENGTH];
    generate_key(key);

    unsigned char plaintext[] = "This is a secret message.";
    unsigned char ciphertext[strlen(plaintext) + 1];

    encrypt(plaintext, key, ciphertext);

    printf("Plaintext: %s\n", plaintext);
    printf("Ciphertext: %s\n", ciphertext);

    unsigned char decrypted_text[strlen(plaintext) + 1];

    decrypt(ciphertext, key, decrypted_text);

    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}