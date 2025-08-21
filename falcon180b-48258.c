//Falcon-180B DATASET v1.0 Category: Encryption ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define KEY_SIZE 8
#define BLOCK_SIZE 16
#define ROUNDS 100

void generate_key(unsigned char* key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(unsigned char* plaintext, unsigned char* key, int rounds, unsigned char* ciphertext) {
    int i, j;
    for (i = 0; i < strlen((char*)plaintext); i += BLOCK_SIZE) {
        for (j = 0; j < BLOCK_SIZE && i + j < strlen((char*)plaintext); j++) {
            ciphertext[i + j] = plaintext[i + j] ^ (key[j % KEY_SIZE] + (i % KEY_SIZE) * rounds);
        }
    }
}

void decrypt(unsigned char* ciphertext, unsigned char* key, int rounds, unsigned char* plaintext) {
    int i, j;
    for (i = 0; i < strlen((char*)ciphertext); i += BLOCK_SIZE) {
        for (j = 0; j < BLOCK_SIZE && i + j < strlen((char*)ciphertext); j++) {
            plaintext[i + j] = ciphertext[i + j] ^ (key[j % KEY_SIZE] + (i % KEY_SIZE) * rounds);
        }
    }
}

int main() {
    unsigned char key[KEY_SIZE];
    unsigned char plaintext[200] = "This is a secret message to be encrypted. ";
    unsigned char ciphertext[200];
    unsigned char decrypted_text[200];

    generate_key(key);

    encrypt(plaintext, key, ROUNDS, ciphertext);

    printf("Encrypted message: %s\n", ciphertext);

    decrypt(ciphertext, key, ROUNDS, decrypted_text);

    printf("Decrypted message: %s\n", decrypted_text);

    return 0;
}