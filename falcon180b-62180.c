//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

void generate_key(char* key) {
    srand(time(NULL));
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

void encrypt(char* plaintext, char* key, char* ciphertext) {
    for (int i = 0; i < strlen(plaintext); i++) {
        if (isalpha(plaintext[i])) {
            ciphertext[i] = plaintext[i] + (key[i % KEY_LENGTH] - 'a');
        } else {
            ciphertext[i] = plaintext[i];
        }
    }
}

void decrypt(char* ciphertext, char* key, char* plaintext) {
    for (int i = 0; i < strlen(ciphertext); i++) {
        if (isalpha(ciphertext[i])) {
            plaintext[i] = ciphertext[i] - (key[i % KEY_LENGTH] - 'a');
        } else {
            plaintext[i] = ciphertext[i];
        }
    }
}

int main() {
    char plaintext[100];
    char key[KEY_LENGTH + 1];
    char ciphertext[100];
    printf("Enter the plaintext message: ");
    fgets(plaintext, 100, stdin);
    generate_key(key);
    encrypt(plaintext, key, ciphertext);
    printf("Ciphertext: %s\n", ciphertext);
    printf("Enter the key: ");
    fgets(key, KEY_LENGTH + 1, stdin);
    decrypt(ciphertext, key, plaintext);
    printf("Decrypted message: %s\n", plaintext);
    return 0;
}