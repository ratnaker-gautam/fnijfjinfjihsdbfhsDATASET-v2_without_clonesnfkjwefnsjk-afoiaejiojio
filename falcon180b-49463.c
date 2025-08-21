//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(char *key) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(char *plaintext, char *key, char *ciphertext) {
    int i, j, k, l;
    char temp[KEY_SIZE];

    for (i = 0; i < strlen(plaintext); i += BLOCK_SIZE) {
        strncpy(temp, plaintext + i, BLOCK_SIZE);

        for (j = 0; j < BLOCK_SIZE; j++) {
            ciphertext[i + j] = temp[j] ^ key[j % KEY_SIZE];
        }
    }
}

void decrypt(char *ciphertext, char *key, char *plaintext) {
    int i, j, k, l;
    char temp[KEY_SIZE];

    for (i = 0; i < strlen(ciphertext); i += BLOCK_SIZE) {
        strncpy(temp, ciphertext + i, BLOCK_SIZE);

        for (j = 0; j < BLOCK_SIZE; j++) {
            plaintext[i + j] = temp[j] ^ key[j % KEY_SIZE];
        }
    }
}

int main() {
    char plaintext[100], key[KEY_SIZE], ciphertext[100];
    generate_key(key);

    printf("Enter the plaintext: ");
    scanf("%s", plaintext);

    encrypt(plaintext, key, ciphertext);
    printf("Ciphertext: %s\n", ciphertext);

    decrypt(ciphertext, key, plaintext);
    printf("Decrypted text: %s\n", plaintext);

    return 0;
}