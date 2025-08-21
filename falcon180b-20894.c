//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(unsigned char *key) {
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(unsigned char *key, unsigned char *plaintext, unsigned char *ciphertext) {
    int j = 0;
    for (int i = 0; i < strlen(plaintext); i += BLOCK_SIZE) {
        unsigned char block[BLOCK_SIZE];
        strncpy(block, plaintext + i, BLOCK_SIZE);
        for (int k = 0; k < BLOCK_SIZE; k++) {
            ciphertext[j++] = block[k] ^ key[k % KEY_SIZE];
        }
    }
}

void decrypt(unsigned char *key, unsigned char *ciphertext, unsigned char *plaintext) {
    int j = 0;
    for (int i = 0; i < strlen(ciphertext); i += BLOCK_SIZE) {
        unsigned char block[BLOCK_SIZE];
        strncpy(block, ciphertext + i, BLOCK_SIZE);
        for (int k = 0; k < BLOCK_SIZE; k++) {
            plaintext[j++] = block[k] ^ key[k % KEY_SIZE];
        }
    }
}

int main() {
    unsigned char key[KEY_SIZE];
    generate_key(key);

    unsigned char plaintext[] = "The quick brown fox jumps over the lazy dog.";
    unsigned char ciphertext[strlen(plaintext)];

    encrypt(key, plaintext, ciphertext);

    printf("Encrypted message: %s\n", ciphertext);

    unsigned char decrypted_text[strlen(plaintext)];

    decrypt(key, ciphertext, decrypted_text);

    printf("Decrypted message: %s\n", decrypted_text);

    return 0;
}