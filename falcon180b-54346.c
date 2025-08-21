//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(unsigned char *key) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(unsigned char *plaintext, unsigned char *key, unsigned char *ciphertext) {
    int i, j;
    for (i = 0, j = 0; i < strlen(plaintext); i += BLOCK_SIZE, j += BLOCK_SIZE) {
        int block_size = (strlen(plaintext) - i > BLOCK_SIZE)? BLOCK_SIZE : strlen(plaintext) - i;
        unsigned char block[BLOCK_SIZE];
        strncpy(block, plaintext + i, block_size);
        block[block_size] = '\0';
        int key_index = 0;
        for (int k = 0; k < block_size; k++) {
            ciphertext[j + k] = block[k] ^ key[key_index];
            key_index = (key_index + 1) % KEY_SIZE;
        }
    }
}

void decrypt(unsigned char *ciphertext, unsigned char *key, unsigned char *plaintext) {
    int i, j;
    for (i = 0, j = 0; i < strlen(ciphertext); i += BLOCK_SIZE, j += BLOCK_SIZE) {
        int block_size = (strlen(ciphertext) - i > BLOCK_SIZE)? BLOCK_SIZE : strlen(ciphertext) - i;
        unsigned char block[BLOCK_SIZE];
        strncpy(block, ciphertext + i, block_size);
        block[block_size] = '\0';
        int key_index = 0;
        for (int k = 0; k < block_size; k++) {
            plaintext[j + k] = block[k] ^ key[key_index];
            key_index = (key_index + 1) % KEY_SIZE;
        }
    }
}

int main() {
    unsigned char key[KEY_SIZE];
    generate_key(key);
    unsigned char plaintext[100] = "This is a secret message.";
    unsigned char ciphertext[100];
    encrypt(plaintext, key, ciphertext);
    printf("Ciphertext: %s\n", ciphertext);
    unsigned char decrypted_text[100];
    decrypt(ciphertext, key, decrypted_text);
    printf("Decrypted text: %s\n", decrypted_text);
    return 0;
}