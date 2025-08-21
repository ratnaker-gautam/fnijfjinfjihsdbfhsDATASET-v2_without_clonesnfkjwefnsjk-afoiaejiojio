//Falcon-180B DATASET v1.0 Category: Encryption ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 256
#define MAX_TEXT_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    int shift;
} CaesarCipher;

void generate_key(CaesarCipher *cipher, int key_length) {
    char *chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    int i;

    for (i = 0; i < key_length; i++) {
        cipher->key[i] = chars[rand() % strlen(chars)];
    }

    cipher->key_length = key_length;
    cipher->shift = rand() % 26;
}

void encrypt(char *text, CaesarCipher *cipher) {
    int i;

    for (i = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            if (isupper(text[i])) {
                text[i] = (text[i] - 'A' + cipher->shift) % 26 + 'A';
            } else {
                text[i] = (text[i] - 'a' + cipher->shift) % 26 + 'a';
            }
        }
    }
}

void decrypt(char *text, CaesarCipher *cipher) {
    int i;

    for (i = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            if (isupper(text[i])) {
                text[i] = (text[i] - 'A' - cipher->shift + 26) % 26 + 'A';
            } else {
                text[i] = (text[i] - 'a' - cipher->shift + 26) % 26 + 'a';
            }
        }
    }
}

int main() {
    CaesarCipher cipher;
    char text[MAX_TEXT_LENGTH];

    generate_key(&cipher, rand() % MAX_KEY_LENGTH + 1);

    printf("Enter the text to be encrypted: ");
    fgets(text, MAX_TEXT_LENGTH, stdin);

    encrypt(text, &cipher);
    printf("Encrypted text: %s\n", text);

    decrypt(text, &cipher);
    printf("Decrypted text: %s\n", text);

    return 0;
}