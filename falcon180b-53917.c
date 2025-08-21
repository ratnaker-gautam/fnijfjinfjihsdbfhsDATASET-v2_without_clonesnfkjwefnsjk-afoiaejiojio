//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

void generate_key(char *key) {
    for (int i = 0; i < KEY_LENGTH; i++) {
        char c = rand() % 26 + 'A';
        key[i] = c;
    }
}

void encrypt(char *message, char *key, char *ciphertext) {
    int message_length = strlen(message);
    int key_index = 0;
    for (int i = 0; i < message_length; i++) {
        if (isalpha(message[i])) {
            char c = toupper(message[i]);
            int index = (c - 'A') % 26;
            ciphertext[i] = (char)(index + 'A');
        } else {
            ciphertext[i] = message[i];
        }
    }
}

void decrypt(char *ciphertext, char *key, char *message) {
    int ciphertext_length = strlen(ciphertext);
    int key_index = 0;
    for (int i = 0; i < ciphertext_length; i++) {
        if (isalpha(ciphertext[i])) {
            char c = toupper(ciphertext[i]);
            int index = (c - 'A') % 26;
            message[i] = (char)(index + 'A');
        } else {
            message[i] = ciphertext[i];
        }
    }
}

void main() {
    char message[100];
    char key[KEY_LENGTH];
    char ciphertext[100];

    printf("Enter a message: ");
    fgets(message, 100, stdin);

    generate_key(key);

    encrypt(message, key, ciphertext);

    printf("Encrypted message: %s\n", ciphertext);

    decrypt(ciphertext, key, message);

    printf("Decrypted message: %s\n", message);
}