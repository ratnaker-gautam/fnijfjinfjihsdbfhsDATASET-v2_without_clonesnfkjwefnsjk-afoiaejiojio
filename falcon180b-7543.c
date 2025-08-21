//Falcon-180B DATASET v1.0 Category: Encryption ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 64
#define ROUNDS 10

void generate_key(unsigned char* key) {
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt_block(unsigned char* plaintext, unsigned char* key, unsigned char* ciphertext) {
    for (int i = 0; i < BLOCK_SIZE; i += KEY_SIZE) {
        for (int j = 0; j < KEY_SIZE; j++) {
            int index = i + j;
            if (index >= BLOCK_SIZE) {
                index -= BLOCK_SIZE;
            }
            ciphertext[index] = plaintext[index] ^ key[j];
        }
    }
}

void decrypt_block(unsigned char* ciphertext, unsigned char* key, unsigned char* plaintext) {
    for (int i = 0; i < BLOCK_SIZE; i += KEY_SIZE) {
        for (int j = 0; j < KEY_SIZE; j++) {
            int index = i + j;
            if (index >= BLOCK_SIZE) {
                index -= BLOCK_SIZE;
            }
            plaintext[index] = ciphertext[index] ^ key[j];
        }
    }
}

int main() {
    unsigned char key[KEY_SIZE];
    generate_key(key);

    unsigned char plaintext[BLOCK_SIZE] = "Hello, world!";
    unsigned char ciphertext[BLOCK_SIZE];

    for (int i = 0; i < ROUNDS; i++) {
        encrypt_block(plaintext, key, ciphertext);
        decrypt_block(ciphertext, key, plaintext);
    }

    printf("Plaintext: %s\n", plaintext);
    printf("Ciphertext: %s\n", ciphertext);

    return 0;
}