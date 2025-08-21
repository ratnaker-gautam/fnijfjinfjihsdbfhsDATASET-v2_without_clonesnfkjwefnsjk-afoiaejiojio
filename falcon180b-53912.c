//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 64
#define MAX_PLAINTEXT_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    char plaintext[MAX_PLAINTEXT_LENGTH];
    char ciphertext[MAX_PLAINTEXT_LENGTH];
} Cipher;

void generateKey(char *key, int keyLength) {
    for (int i = 0; i < keyLength; i++) {
        char c = rand() % 26 + 'A';
        key[i] = c;
    }
    key[keyLength] = '\0';
}

void encrypt(Cipher *cipher) {
    int keyLength = strlen(cipher->key);
    for (int i = 0; i < strlen(cipher->plaintext); i++) {
        char c = cipher->plaintext[i];
        if (isalpha(c)) {
            char k = cipher->key[i % keyLength];
            cipher->ciphertext[i] = (c + k - 'A' + 26) % 26 + 'A';
        } else {
            cipher->ciphertext[i] = c;
        }
    }
    cipher->ciphertext[strlen(cipher->plaintext)] = '\0';
}

void decrypt(Cipher *cipher) {
    int keyLength = strlen(cipher->key);
    for (int i = 0; i < strlen(cipher->ciphertext); i++) {
        char c = cipher->ciphertext[i];
        if (isalpha(c)) {
            char k = cipher->key[i % keyLength];
            cipher->plaintext[i] = (c - k + 26) % 26 + 'A';
        } else {
            cipher->plaintext[i] = c;
        }
    }
    cipher->plaintext[strlen(cipher->ciphertext)] = '\0';
}

int main() {
    Cipher cipher;
    generateKey(cipher.key, MAX_KEY_LENGTH);
    printf("Enter plaintext to encrypt: ");
    fgets(cipher.plaintext, MAX_PLAINTEXT_LENGTH, stdin);
    encrypt(&cipher);
    printf("Encrypted text: %s\n", cipher.ciphertext);
    printf("Enter encrypted text to decrypt: ");
    fgets(cipher.ciphertext, MAX_PLAINTEXT_LENGTH, stdin);
    decrypt(&cipher);
    printf("Decrypted text: %s\n", cipher.plaintext);
    return 0;
}