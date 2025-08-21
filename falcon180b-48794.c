//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 10

void generate_key(char key[SIZE]) {
    int i;
    for (i = 0; i < SIZE; i++) {
        key[i] = rand() % 26 + 'A';
    }
}

void encrypt(char plaintext[SIZE], char key[SIZE], char ciphertext[SIZE]) {
    int i;
    for (i = 0; i < SIZE; i++) {
        ciphertext[i] = plaintext[i] + key[i];
        if (ciphertext[i] > 'Z') {
            ciphertext[i] = ciphertext[i] - 26;
        }
    }
}

void decrypt(char ciphertext[SIZE], char key[SIZE], char plaintext[SIZE]) {
    int i;
    for (i = 0; i < SIZE; i++) {
        plaintext[i] = ciphertext[i] - key[i];
        if (plaintext[i] < 'A') {
            plaintext[i] = plaintext[i] + 26;
        }
    }
}

int main() {
    char plaintext[SIZE] = "HELLO WORLD";
    char key[SIZE];
    char ciphertext[SIZE];

    generate_key(key);

    printf("Plaintext: %s\n", plaintext);
    printf("Key: %s\n", key);

    encrypt(plaintext, key, ciphertext);

    printf("Ciphertext: %s\n", ciphertext);

    decrypt(ciphertext, key, plaintext);

    printf("Decrypted text: %s\n", plaintext);

    return 0;
}