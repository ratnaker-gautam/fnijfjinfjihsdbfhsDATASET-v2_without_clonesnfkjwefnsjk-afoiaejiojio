//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(unsigned char* key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void print_key(unsigned char* key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        printf("%02X ", key[i]);
    }
    printf("\n");
}

void encrypt(unsigned char* plaintext, unsigned char* key, unsigned char* ciphertext) {
    for (int i = 0; i < strlen(plaintext); i += BLOCK_SIZE) {
        unsigned char block[BLOCK_SIZE];
        memset(block, 0, BLOCK_SIZE);
        strncpy(block, plaintext + i, BLOCK_SIZE);

        for (int j = 0; j < BLOCK_SIZE; j++) {
            ciphertext[i + j] = block[j] ^ key[j];
        }
    }
}

void decrypt(unsigned char* ciphertext, unsigned char* key, unsigned char* plaintext) {
    for (int i = 0; i < strlen(ciphertext); i += BLOCK_SIZE) {
        unsigned char block[BLOCK_SIZE];
        memset(block, 0, BLOCK_SIZE);
        strncpy(block, ciphertext + i, BLOCK_SIZE);

        for (int j = 0; j < BLOCK_SIZE; j++) {
            plaintext[i + j] = block[j] ^ key[j];
        }
    }
}

int main() {
    srand(time(NULL));

    unsigned char key[KEY_SIZE];
    generate_key(key);
    print_key(key);

    char plaintext[1000] = "This is a secret message. ";
    char ciphertext[1000];

    encrypt(plaintext, key, ciphertext);
    printf("Ciphertext: %s\n", ciphertext);

    char plaintext2[1000];
    decrypt(ciphertext, key, plaintext2);
    printf("Decrypted text: %s\n", plaintext2);

    return 0;
}