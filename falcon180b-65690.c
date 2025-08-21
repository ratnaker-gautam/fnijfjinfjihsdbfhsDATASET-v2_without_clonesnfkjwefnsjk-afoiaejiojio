//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8
#define IV_SIZE 16

typedef struct {
    char key[KEY_SIZE];
    char iv[IV_SIZE];
} symmetric_key;

void generate_key(char key[KEY_SIZE]) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

void generate_iv(char iv[IV_SIZE]) {
    for (int i = 0; i < IV_SIZE; i++) {
        iv[i] = rand() % 256;
    }
}

void encrypt(char input[BLOCK_SIZE], symmetric_key key, char output[BLOCK_SIZE]) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        output[i] = input[i] ^ key.key[i % KEY_SIZE];
    }
}

void decrypt(char input[BLOCK_SIZE], symmetric_key key, char output[BLOCK_SIZE]) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        output[i] = input[i] ^ key.key[i % KEY_SIZE];
    }
}

int main() {
    char key[KEY_SIZE];
    char iv[IV_SIZE];
    generate_key(key);
    generate_iv(iv);

    char input[BLOCK_SIZE] = "Hello, World!";
    char output[BLOCK_SIZE];
    symmetric_key symmetric_key = {.key = key,.iv = iv };

    encrypt(input, symmetric_key, output);
    printf("Encrypted message: %s\n", output);

    decrypt(output, symmetric_key, input);
    printf("Decrypted message: %s\n", input);

    return 0;
}