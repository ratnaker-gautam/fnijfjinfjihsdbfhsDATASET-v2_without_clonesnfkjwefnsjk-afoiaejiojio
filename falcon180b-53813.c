//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

typedef struct {
    char key[KEY_SIZE];
    int key_size;
    int block_size;
} block_cipher;

void generate_key(char *key, int key_size) {
    int i;
    for (i = 0; i < key_size; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[key_size] = '\0';
}

void encrypt(char *plaintext, char *key, int key_size, int block_size) {
    int i, j, n;
    char ciphertext[strlen(plaintext)];
    for (i = 0, n = 0; i < strlen(plaintext); i++) {
        if (i % block_size == 0) {
            ciphertext[n++] = rand() % 26 + 'a';
        }
        ciphertext[n++] = plaintext[i] ^ key[i % key_size];
    }
    ciphertext[n] = '\0';
    printf("Encrypted text: %s\n", ciphertext);
}

void decrypt(char *ciphertext, char *key, int key_size, int block_size) {
    int i, j, n;
    char plaintext[strlen(ciphertext)];
    for (i = 0, n = 0; i < strlen(ciphertext); i++) {
        if (i % block_size == 0) {
            plaintext[n++] = rand() % 26 + 'a';
        }
        plaintext[n++] = ciphertext[i] ^ key[i % key_size];
    }
    plaintext[n] = '\0';
    printf("Decrypted text: %s\n", plaintext);
}

int main() {
    block_cipher cipher;
    generate_key(cipher.key, KEY_SIZE);
    cipher.key_size = KEY_SIZE;
    cipher.block_size = BLOCK_SIZE;

    char plaintext[100] = "The world ended, and we are the only ones left. We must survive.";
    char ciphertext[100];

    encrypt(plaintext, cipher.key, cipher.key_size, cipher.block_size);
    decrypt(ciphertext, cipher.key, cipher.key_size, cipher.block_size);

    return 0;
}