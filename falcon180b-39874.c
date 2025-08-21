//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(unsigned char* key) {
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = (unsigned char) rand() % 256;
    }
}

void encrypt(unsigned char* key, unsigned char* plaintext, unsigned char* ciphertext) {
    for (int i = 0; i < strlen((char*) plaintext); i += BLOCK_SIZE) {
        unsigned char block[BLOCK_SIZE];
        strncpy((char*) block, (char*) plaintext + i, BLOCK_SIZE);
        for (int j = 0; j < BLOCK_SIZE; j++) {
            ciphertext[i + j] = block[j] ^ key[j];
        }
    }
}

void decrypt(unsigned char* key, unsigned char* ciphertext, unsigned char* plaintext) {
    for (int i = 0; i < strlen((char*) ciphertext); i += BLOCK_SIZE) {
        unsigned char block[BLOCK_SIZE];
        strncpy((char*) block, (char*) ciphertext + i, BLOCK_SIZE);
        for (int j = 0; j < BLOCK_SIZE; j++) {
            plaintext[i + j] = block[j] ^ key[j];
        }
    }
}

int main() {
    unsigned char key[KEY_SIZE];
    generate_key(key);

    unsigned char plaintext[] = "This is a secret message. ";
    unsigned char ciphertext[strlen((char*) plaintext)];
    encrypt(key, plaintext, ciphertext);

    printf("Ciphertext: %s\n", ciphertext);

    unsigned char decrypted_text[strlen((char*) plaintext)];
    decrypt(key, ciphertext, decrypted_text);

    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}