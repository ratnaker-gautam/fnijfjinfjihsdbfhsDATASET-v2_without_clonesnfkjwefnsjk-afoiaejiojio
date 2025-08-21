//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: automated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

// Function prototypes
void generate_key(char *key);
void encrypt(char *plaintext, char *key);
void decrypt(char *ciphertext, char *key);

int main() {
    char plaintext[100];
    char ciphertext[100];
    char key[KEY_LENGTH + 1];

    printf("Enter plaintext: ");
    fgets(plaintext, sizeof(plaintext), stdin);

    generate_key(key);

    encrypt(plaintext, key);
    printf("Ciphertext: %s\n", ciphertext);

    decrypt(ciphertext, key);
    printf("Plaintext: %s\n", ciphertext);

    return 0;
}

void generate_key(char *key) {
    int i;
    for (i = 0; i < KEY_LENGTH; i++) {
        key[i] = (char) rand() % 26 + 'A';
    }
    key[KEY_LENGTH] = '\0';
}

void encrypt(char *plaintext, char *key) {
    int i, j, n;
    char ciphertext[BLOCK_SIZE * (strlen(plaintext) + 1)];

    n = strlen(plaintext);
    for (i = 0, j = 0; i < n; i++) {
        if (isalpha(plaintext[i])) {
            ciphertext[j++] = (char) ((int) plaintext[i] + (int) key[i % KEY_LENGTH]);
        } else {
            ciphertext[j++] = plaintext[i];
        }
    }
    ciphertext[j] = '\0';

    strcpy(plaintext, ciphertext);
}

void decrypt(char *ciphertext, char *key) {
    int i, j, n;
    char plaintext[BLOCK_SIZE * (strlen(ciphertext) + 1)];

    n = strlen(ciphertext);
    for (i = 0, j = 0; i < n; i++) {
        if (isalpha(ciphertext[i])) {
            plaintext[j++] = (char) ((int) ciphertext[i] - (int) key[i % KEY_LENGTH]);
        } else {
            plaintext[j++] = ciphertext[i];
        }
    }
    plaintext[j] = '\0';

    strcpy(ciphertext, plaintext);
}