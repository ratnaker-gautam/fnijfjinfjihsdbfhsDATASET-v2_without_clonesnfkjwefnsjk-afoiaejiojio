//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_KEY_LENGTH 32
#define MAX_CIPHER_LENGTH 256

typedef struct {
    char key[MAX_KEY_LENGTH];
    char cipher[MAX_CIPHER_LENGTH];
} Cipher;

void generateKey(Cipher* cipher) {
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        cipher->key[i] = rand() % 26 + 'a';
    }
    cipher->key[MAX_KEY_LENGTH - 1] = '\0';
}

void generateCipher(Cipher* cipher) {
    for (int i = 0; i < MAX_CIPHER_LENGTH; i++) {
        cipher->cipher[i] = rand() % 26 + 'a';
    }
    cipher->cipher[MAX_CIPHER_LENGTH - 1] = '\0';
}

void encrypt(char* plaintext, Cipher* cipher, char* ciphertext) {
    int plaintextLength = strlen(plaintext);
    int ciphertextLength = strlen(ciphertext) - 1;
    for (int i = 0; i < plaintextLength; i++) {
        if (isalpha(plaintext[i])) {
            ciphertext[i] = cipher->cipher[(int)plaintext[i] - 97];
        } else {
            ciphertext[i] = plaintext[i];
        }
    }
    ciphertext[ciphertextLength] = '\0';
}

void decrypt(char* ciphertext, Cipher* cipher, char* plaintext) {
    int ciphertextLength = strlen(ciphertext);
    int plaintextLength = strlen(plaintext) - 1;
    for (int i = 0; i < ciphertextLength; i++) {
        if (isalpha(ciphertext[i])) {
            plaintext[i] = cipher->key[(int)ciphertext[i] - 97];
        } else {
            plaintext[i] = ciphertext[i];
        }
    }
    plaintext[plaintextLength] = '\0';
}

int main() {
    Cipher cipher;
    generateKey(&cipher);
    generateCipher(&cipher);

    char plaintext[] = "Hello, world!";
    char ciphertext[MAX_CIPHER_LENGTH];
    encrypt(plaintext, &cipher, ciphertext);

    printf("Ciphertext: %s\n", ciphertext);

    char decryptedText[MAX_CIPHER_LENGTH];
    decrypt(ciphertext, &cipher, decryptedText);

    printf("Decrypted Text: %s\n", decryptedText);

    return 0;
}