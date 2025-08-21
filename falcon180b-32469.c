//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8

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

int main() {
    srand(time(NULL));

    int plaintext[SIZE][SIZE], key[SIZE][SIZE], ciphertext[SIZE][SIZE];

    generate_key(key);
    print_key(key);

    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            plaintext[i][j] = rand() % 2;
        }
    }

    encrypt(plaintext, key, ciphertext);
    printf("Ciphertext:\n");
    print_key(ciphertext);

    decrypt(ciphertext, key, plaintext);
    printf("Plaintext:\n");
    print_key(plaintext);

    return 0;
}