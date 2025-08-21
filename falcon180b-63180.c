//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY "mysecretkey"
#define BLOCK_SIZE 16

void encrypt(char* plaintext, char* ciphertext, int* pos) {
    int i = 0;
    char block[BLOCK_SIZE + 1] = "";

    while (i < strlen(plaintext)) {
        strncat(block, plaintext + i, BLOCK_SIZE);
        i += BLOCK_SIZE;
    }

    int j = 0;
    while (j < strlen(block)) {
        char c = tolower(block[j]);
        if (isalpha(c)) {
            c = (c - 97 + *pos) % 26 + 97;
        } else {
            c = block[j];
        }
        ciphertext[j] = c;
        j++;
    }
}

void decrypt(char* ciphertext, char* plaintext, int* pos) {
    int i = 0;
    char block[BLOCK_SIZE + 1] = "";

    while (i < strlen(ciphertext)) {
        strncat(block, ciphertext + i, BLOCK_SIZE);
        i += BLOCK_SIZE;
    }

    int j = 0;
    while (j < strlen(block)) {
        char c = tolower(block[j]);
        if (isalpha(c)) {
            c = (c - 97 - *pos + 26) % 26 + 97;
        } else {
            c = block[j];
        }
        plaintext[j] = c;
        j++;
    }
}

int main() {
    char plaintext[1000];
    char ciphertext[1000];
    int pos = 0;

    printf("Enter plaintext: ");
    fgets(plaintext, 1000, stdin);

    encrypt(plaintext, ciphertext, &pos);

    printf("Ciphertext: %s\n", ciphertext);

    decrypt(ciphertext, plaintext, &pos);

    printf("Decrypted text: %s\n", plaintext);

    return 0;
}