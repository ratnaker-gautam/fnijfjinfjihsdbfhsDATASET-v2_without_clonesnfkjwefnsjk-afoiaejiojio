//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_TEXT_LENGTH 1000

void generate_key(char *key, int length) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_-+={}[];:,.<>?/\\|";
    int i;

    for (i = 0; i < length; i++) {
        key[i] = charset[rand() % strlen(charset)];
    }

    key[length] = '\0';
}

void encrypt(char *key, char *text, char *cipher) {
    int i, j;

    for (i = 0, j = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            if (isupper(text[i])) {
                cipher[j] = (char) (((int) text[i] + (int) key[j]) % 26 + 65);
            } else {
                cipher[j] = (char) (((int) text[i] + (int) key[j]) % 26 + 97);
            }
            j++;
        } else {
            cipher[j] = text[i];
            j++;
        }
    }

    cipher[j] = '\0';
}

void decrypt(char *key, char *cipher, char *text) {
    int i, j;

    for (i = 0, j = 0; i < strlen(cipher); i++) {
        if (isalpha(cipher[i])) {
            if (isupper(cipher[i])) {
                text[j] = (char) (((int) cipher[i] - (int) key[j]) % 26 + 65);
            } else {
                text[j] = (char) (((int) cipher[i] - (int) key[j]) % 26 + 97);
            }
            j++;
        } else {
            text[j] = cipher[i];
            j++;
        }
    }

    text[j] = '\0';
}

int main() {
    char key[MAX_KEY_LENGTH];
    char text[MAX_TEXT_LENGTH];
    char cipher[MAX_TEXT_LENGTH];

    printf("Enter the plaintext message: ");
    fgets(text, MAX_TEXT_LENGTH, stdin);

    printf("Enter the encryption key: ");
    generate_key(key, strlen(text));

    encrypt(key, text, cipher);

    printf("Ciphertext: %s\n", cipher);

    printf("Enter the decryption key: ");
    generate_key(key, strlen(text));

    decrypt(key, cipher, text);

    printf("Decrypted message: %s\n", text);

    return 0;
}