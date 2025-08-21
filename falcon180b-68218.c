//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 16

void generate_key(int key[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            key[i][j] = rand() % 2;
        }
    }
}

void print_key(int key[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", key[i][j]);
        }
        printf("\n");
    }
}

void encrypt(int plaintext[SIZE][SIZE], int key[SIZE][SIZE], int ciphertext[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            ciphertext[i][j] = plaintext[i][j] ^ key[i][j];
        }
    }
}

void decrypt(int ciphertext[SIZE][SIZE], int key[SIZE][SIZE], int plaintext[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            plaintext[i][j] = ciphertext[i][j] ^ key[i][j];
        }
    }
}

void main() {
    int plaintext[SIZE][SIZE], key[SIZE][SIZE], ciphertext[SIZE][SIZE];
    srand(time(NULL));
    generate_key(key);
    printf("Key:\n");
    print_key(key);

    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            plaintext[i][j] = rand() % 2;
        }
    }

    printf("\nPlaintext:\n");
    print_key(plaintext);

    encrypt(plaintext, key, ciphertext);

    printf("\nCiphertext:\n");
    print_key(ciphertext);

    decrypt(ciphertext, key, plaintext);

    printf("\nDecrypted text:\n");
    print_key(plaintext);
}