//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(char *key) {
    int i = 0;
    while (i < KEY_SIZE) {
        char c = rand() % 26 + 'a';
        if (isupper(c)) {
            c += 'A' - 'a';
        }
        key[i++] = c;
    }
    key[KEY_SIZE] = '\0';
}

void encrypt(char *message, char *key) {
    int i = 0, j = 0;
    while (i < strlen(message)) {
        char c = toupper(message[i]);
        if (isalpha(c)) {
            c = (c + key[j % KEY_SIZE]) % 26 + 'A';
        }
        strcat(message, &c);
        i++;
        j++;
    }
}

void decrypt(char *message, char *key) {
    int i = 0, j = 0;
    while (i < strlen(message)) {
        char c = toupper(message[i]);
        if (isalpha(c)) {
            c = (c - key[j % KEY_SIZE] + 26) % 26 + 'A';
        }
        strcat(message, &c);
        i++;
        j++;
    }
}

int main() {
    char message[100], key[KEY_SIZE + 1];
    printf("Enter a message to encrypt: ");
    fgets(message, sizeof(message), stdin);
    generate_key(key);
    encrypt(message, key);
    printf("Encrypted message: %s\n", message);

    printf("Enter the key: ");
    fgets(key, sizeof(key), stdin);
    decrypt(message, key);
    printf("Decrypted message: %s\n", message);

    return 0;
}