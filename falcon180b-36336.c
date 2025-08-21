//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_TEXT_LENGTH 1000

void generate_key(char* key, int key_length) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    for (int i = 0; i < key_length; i++) {
        key[i] = charset[rand() % strlen(charset)];
    }
}

void encrypt(char* text, char* key, int key_length) {
    for (int i = 0; i < strlen(text); i++) {
        char c = toupper(text[i]);
        if (isalpha(c)) {
            int index = c - 'A';
            index = (index + key_length) % 26;
            text[i] = 'A' + index;
        }
    }
}

void decrypt(char* text, char* key, int key_length) {
    for (int i = 0; i < strlen(text); i++) {
        char c = toupper(text[i]);
        if (isalpha(c)) {
            int index = c - 'A';
            index = (index - key_length + 26) % 26;
            text[i] = 'A' + index;
        }
    }
}

int main() {
    char key[MAX_KEY_LENGTH];
    char text[MAX_TEXT_LENGTH];

    generate_key(key, strlen(key));

    printf("Enter the text to encrypt:\n");
    fgets(text, MAX_TEXT_LENGTH, stdin);

    encrypt(text, key, strlen(key));

    printf("Encrypted text: %s\n", text);

    decrypt(text, key, strlen(key));

    printf("Decrypted text: %s\n", text);

    return 0;
}