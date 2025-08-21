//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SIZE 1000

char plaintext[SIZE];
char ciphertext[SIZE];
char key[SIZE];

void generate_key() {
    int i;
    for (i = 0; i < strlen(plaintext); i++) {
        key[i] = toupper(plaintext[i]) + 'A';
    }
}

void encrypt() {
    int i, j;
    for (i = 0, j = 0; i < strlen(plaintext); i++) {
        if (isalpha(plaintext[i])) {
            ciphertext[j] = toupper(plaintext[i]) + key[i] - 'A';
            j++;
        }
    }
    ciphertext[j] = '\0';
}

void decrypt() {
    int i, j;
    for (i = 0, j = 0; i < strlen(ciphertext); i++) {
        if (isalpha(ciphertext[i])) {
            plaintext[j] = (ciphertext[i] - key[i] + 'A') % 26;
            j++;
        }
    }
    plaintext[j] = '\0';
}

int main() {
    printf("Enter a plaintext message: ");
    fgets(plaintext, SIZE, stdin);

    generate_key();
    encrypt();

    printf("Encrypted message: %s\n", ciphertext);

    decrypt();

    printf("Decrypted message: %s\n", plaintext);

    return 0;
}