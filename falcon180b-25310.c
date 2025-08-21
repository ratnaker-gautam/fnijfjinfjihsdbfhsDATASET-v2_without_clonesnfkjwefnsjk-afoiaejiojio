//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define KEY_LENGTH 8
#define BLOCK_SIZE 16

void generate_key(char* key) {
    int i;
    for (i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[KEY_LENGTH] = '\0';
}

void encrypt(char* message, char* key, char* ciphertext) {
    int i, j;
    for (i = 0, j = 0; i < strlen(message); i++, j++) {
        if (j == KEY_LENGTH) {
            generate_key(key);
            j = 0;
        }
        if (isalpha(message[i])) {
            ciphertext[i] = (message[i] + key[j]) % 26 + 'A';
        } else {
            ciphertext[i] = message[i];
        }
    }
    ciphertext[strlen(message)] = '\0';
}

void decrypt(char* ciphertext, char* key, char* message) {
    int i, j;
    for (i = 0, j = 0; i < strlen(ciphertext); i++, j++) {
        if (j == KEY_LENGTH) {
            generate_key(key);
            j = 0;
        }
        if (isalpha(ciphertext[i])) {
            message[i] = (ciphertext[i] - key[j] + 26) % 26 + 'A';
        } else {
            message[i] = ciphertext[i];
        }
    }
    message[strlen(ciphertext)] = '\0';
}

int main() {
    char message[1000];
    char key[KEY_LENGTH + 1];
    char ciphertext[1000];

    printf("Enter message to encrypt: ");
    fgets(message, sizeof(message), stdin);

    generate_key(key);
    encrypt(message, key, ciphertext);

    printf("Encrypted message: %s\n", ciphertext);

    decrypt(ciphertext, key, message);

    printf("Decrypted message: %s\n", message);

    return 0;
}