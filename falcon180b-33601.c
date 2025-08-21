//Falcon-180B DATASET v1.0 Category: Encryption ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 16
#define MAX_TEXT_SIZE 1024

void encrypt(char *text, char *key);
void decrypt(char *text, char *key);

int main() {
    char text[MAX_TEXT_SIZE];
    char key[MAX_KEY_SIZE];

    printf("Enter the text to encrypt: ");
    fgets(text, MAX_TEXT_SIZE, stdin);
    text[strcspn(text, "\n")] = '\0';

    printf("Enter the encryption key: ");
    fgets(key, MAX_KEY_SIZE, stdin);
    key[strcspn(key, "\n")] = '\0';

    encrypt(text, key);

    printf("Encrypted text: %s\n", text);

    decrypt(text, key);

    printf("Decrypted text: %s\n", text);

    return 0;
}

void encrypt(char *text, char *key) {
    int i, j, k;
    char ch;

    for (i = 0, j = 0; text[i]; i++) {
        ch = tolower(text[i]);
        if (isalpha(ch)) {
            ch = (ch - 'a' + 13) % 26 + 'a';
        }
        key[j] = ch;
        j = (j + 1) % strlen(key);
    }

    for (i = 0; text[i]; i++) {
        ch = text[i];
        if (isalpha(ch)) {
            ch = (ch - 'a' + 13) % 26 + 'a';
        }
        text[i] = ch;
    }
}

void decrypt(char *text, char *key) {
    int i, j, k;
    char ch;

    for (i = 0, j = 0; text[i]; i++) {
        ch = tolower(text[i]);
        if (isalpha(ch)) {
            ch = (ch - 'a' - 13 + 26) % 26 + 'a';
        }
        key[j] = ch;
        j = (j + 1) % strlen(key);
    }

    for (i = 0; text[i]; i++) {
        ch = text[i];
        if (isalpha(ch)) {
            ch = (ch - 'a' - 13 + 26) % 26 + 'a';
        }
        text[i] = ch;
    }
}