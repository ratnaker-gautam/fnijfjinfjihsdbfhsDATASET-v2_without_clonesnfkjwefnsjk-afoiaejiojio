//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

void encrypt(char *message, char *key) {
    int message_length = strlen(message);
    int key_length = strlen(key);
    int i, j;

    for (i = 0, j = 0; i < message_length; i++, j++) {
        if (j == key_length) {
            j = 0;
        }

        char c = toupper(message[i]);
        if (isalpha(c)) {
            if (isupper(c)) {
                c += key[j] - 'A';
            } else {
                c += key[j] - 'a';
            }
        }

        printf("%c", c);
    }
}

void decrypt(char *encrypted_message, char *key) {
    int encrypted_message_length = strlen(encrypted_message);
    int key_length = strlen(key);
    int i, j;

    for (i = 0, j = 0; i < encrypted_message_length; i++, j++) {
        if (j == key_length) {
            j = 0;
        }

        char c = encrypted_message[i];
        if (isalpha(c)) {
            if (isupper(c)) {
                c -= key[j] - 'A';
            } else {
                c -= key[j] - 'a';
            }
        }

        printf("%c", c);
    }
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];

    printf("Enter message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    printf("Enter encryption key: ");
    fgets(key, MAX_KEY_LENGTH, stdin);

    encrypt(message, key);
    printf("\nEncrypted message: %s\n", message);

    decrypt(message, key);
    printf("\nDecrypted message: %s\n", message);

    return 0;
}