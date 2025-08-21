//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void encrypt(char *key, char *message, char *ciphertext) {
    int i, j, n;
    char plaintext[BLOCK_SIZE];
    char temp[BLOCK_SIZE];

    for (i = 0; i < strlen(message); i += BLOCK_SIZE) {
        n = (strlen(message) - i < BLOCK_SIZE)? strlen(message) - i : BLOCK_SIZE;
        strncpy(plaintext, message + i, n);
        plaintext[n] = '\0';

        for (j = 0; j < n; j++) {
            temp[j] = plaintext[j] ^ key[j % KEY_SIZE];
        }

        strncat(ciphertext, temp, n);
    }
}

void decrypt(char *key, char *ciphertext, char *message) {
    int i, j, n;
    char plaintext[BLOCK_SIZE];
    char temp[BLOCK_SIZE];

    for (i = 0; i < strlen(ciphertext); i += BLOCK_SIZE) {
        n = (strlen(ciphertext) - i < BLOCK_SIZE)? strlen(ciphertext) - i : BLOCK_SIZE;
        strncpy(plaintext, ciphertext + i, n);
        plaintext[n] = '\0';

        for (j = 0; j < n; j++) {
            temp[j] = plaintext[j] ^ key[j % KEY_SIZE];
        }

        strncat(message, temp, n);
    }
}

int main() {
    char key[KEY_SIZE];
    char message[1024];
    char ciphertext[1024];

    printf("Enter encryption key: ");
    fgets(key, KEY_SIZE, stdin);

    printf("Enter message to encrypt: ");
    fgets(message, 1024, stdin);

    encrypt(key, message, ciphertext);

    printf("Encrypted message: %s\n", ciphertext);

    printf("Enter key to decrypt: ");
    fgets(key, KEY_SIZE, stdin);

    printf("Enter encrypted message to decrypt: ");
    fgets(ciphertext, 1024, stdin);

    decrypt(key, ciphertext, message);

    printf("Decrypted message: %s\n", message);

    return 0;
}