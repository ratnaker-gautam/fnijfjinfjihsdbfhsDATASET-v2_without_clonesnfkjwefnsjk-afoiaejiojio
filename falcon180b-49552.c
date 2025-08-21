//Falcon-180B DATASET v1.0 Category: Encryption ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 64

void generate_key(char key[KEY_SIZE]) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

void encrypt(char plaintext[BLOCK_SIZE], char key[KEY_SIZE], char ciphertext[BLOCK_SIZE]) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        if (isalpha(plaintext[i])) {
            ciphertext[i] = (char) (((int) plaintext[i] - 65 + (int) key[i % KEY_SIZE]) % 26 + 65);
        } else {
            ciphertext[i] = plaintext[i];
        }
    }
}

void decrypt(char ciphertext[BLOCK_SIZE], char key[KEY_SIZE], char plaintext[BLOCK_SIZE]) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        if (isalpha(ciphertext[i])) {
            plaintext[i] = (char) (((int) ciphertext[i] - 65 - (int) key[i % KEY_SIZE]) % 26 + 65);
        } else {
            plaintext[i] = ciphertext[i];
        }
    }
}

int main() {
    char plaintext[BLOCK_SIZE] = "Hello, world!";
    char key[KEY_SIZE];
    generate_key(key);

    char ciphertext[BLOCK_SIZE];
    encrypt(plaintext, key, ciphertext);

    printf("Plaintext: %s\n", plaintext);
    printf("Key: %s\n", key);
    printf("Ciphertext: %s\n", ciphertext);

    char decrypted_text[BLOCK_SIZE];
    decrypt(ciphertext, key, decrypted_text);

    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}