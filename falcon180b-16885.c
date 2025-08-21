//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(char* key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[KEY_SIZE] = '\0';
}

void encrypt(char* plaintext, char* key, char* ciphertext) {
    int i = 0, j = 0;
    while (*plaintext) {
        if (isalpha(*plaintext)) {
            int letter = tolower(*plaintext) - 'a';
            letter = (letter + (int)key[i]) % 26;
            letter += 'a';
            ciphertext[j++] = letter;
        }
        plaintext++;
        i = (i + 1) % KEY_SIZE;
    }
    ciphertext[j] = '\0';
}

void decrypt(char* ciphertext, char* key, char* plaintext) {
    int i = 0, j = 0;
    while (*ciphertext) {
        if (isalpha(*ciphertext)) {
            int letter = tolower(*ciphertext) - 'a';
            letter = (26 - (int)key[i] - letter) % 26;
            letter += 'a';
            plaintext[j++] = letter;
        }
        ciphertext++;
        i = (i + 1) % KEY_SIZE;
    }
    plaintext[j] = '\0';
}

int main() {
    char key[KEY_SIZE + 1];
    char plaintext[100];
    char ciphertext[100];

    generate_key(key);

    printf("Enter the plaintext to encrypt: ");
    fgets(plaintext, sizeof(plaintext), stdin);

    encrypt(plaintext, key, ciphertext);

    printf("Encrypted ciphertext: %s\n", ciphertext);

    decrypt(ciphertext, key, plaintext);

    printf("Decrypted plaintext: %s\n", plaintext);

    return 0;
}