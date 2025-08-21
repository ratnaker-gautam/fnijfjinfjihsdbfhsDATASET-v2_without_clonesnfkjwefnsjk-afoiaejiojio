//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(char *key) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[KEY_SIZE] = '\0';
}

void encrypt(char *message, char *key) {
    int i, j;
    char plaintext[BLOCK_SIZE];
    char ciphertext[BLOCK_SIZE];

    for (i = 0; i < strlen(message); i += BLOCK_SIZE) {
        strncpy(plaintext, message + i, BLOCK_SIZE);
        plaintext[BLOCK_SIZE - 1] = '\0';

        for (j = 0; j < BLOCK_SIZE; j++) {
            ciphertext[j] = plaintext[j] ^ key[j % KEY_SIZE];
        }

        strcat(ciphertext, "\n");
        strcat(ciphertext, plaintext);
        strcat(message, ciphertext);
    }
}

void decrypt(char *message, char *key) {
    int i, j;
    char plaintext[BLOCK_SIZE];
    char ciphertext[BLOCK_SIZE];

    for (i = 0; i < strlen(message); i += BLOCK_SIZE + 1) {
        strncpy(ciphertext, message + i, BLOCK_SIZE);
        ciphertext[BLOCK_SIZE - 1] = '\0';

        for (j = 0; j < BLOCK_SIZE; j++) {
            plaintext[j] = ciphertext[j] ^ key[j % KEY_SIZE];
        }

        strcat(plaintext, "\n");
        strcat(plaintext, ciphertext);
        strcat(message, plaintext);
    }
}

int main() {
    char message[1000];
    char key[KEY_SIZE + 1];

    printf("Enter a message to encrypt:\n");
    fgets(message, sizeof(message), stdin);

    generate_key(key);

    printf("Encrypting message...\n");
    encrypt(message, key);

    printf("Encrypted message:\n%s", message);

    printf("\nEnter the key to decrypt the message:\n");
    fgets(key, sizeof(key), stdin);

    decrypt(message, key);

    printf("\nDecrypted message:\n%s", message);

    return 0;
}