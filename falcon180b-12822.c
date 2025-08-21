//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 256

void init(int key[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            key[i][j] = rand() % 256;
        }
    }
}

void encrypt(char *plaintext, int key[SIZE][SIZE], char *ciphertext) {
    int i, j, k, n;
    int len = strlen(plaintext);

    for (i = 0, j = 0; i < len; i++, j++) {
        if (j == SIZE) {
            for (k = 0; k < SIZE; k++) {
                plaintext[i] ^= key[k][j - SIZE];
            }
            j = 0;
        }
        ciphertext[i] = plaintext[i] ^ key[j][i % SIZE];
    }
}

void decrypt(char *ciphertext, int key[SIZE][SIZE], char *plaintext) {
    int i, j, k, n;
    int len = strlen(ciphertext);

    for (i = 0, j = 0; i < len; i++, j++) {
        if (j == SIZE) {
            for (k = 0; k < SIZE; k++) {
                ciphertext[i] ^= key[k][j - SIZE];
            }
            j = 0;
        }
        plaintext[i] = ciphertext[i] ^ key[j][i % SIZE];
    }
}

int main() {
    int key[SIZE][SIZE];
    char plaintext[100], ciphertext[100];
    int i;

    init(key);

    printf("Enter plaintext: ");
    scanf("%s", plaintext);

    encrypt(plaintext, key, ciphertext);

    printf("Ciphertext: %s\n", ciphertext);

    decrypt(ciphertext, key, plaintext);

    printf("Decrypted text: %s\n", plaintext);

    return 0;
}