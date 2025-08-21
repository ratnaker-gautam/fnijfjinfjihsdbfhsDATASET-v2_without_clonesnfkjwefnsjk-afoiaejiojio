//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

void generate_key(char *key, int key_length) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    srand(time(NULL));
    for (int i = 0; i < key_length; i++) {
        key[i] = charset[rand() % strlen(charset)];
    }
    key[key_length] = '\0';
}

void encrypt(char *message, char *key, char *ciphertext) {
    int message_length = strlen(message);
    int key_length = strlen(key);
    int j = 0;
    for (int i = 0; i < message_length; i++) {
        char c = tolower(message[i]);
        if (isalpha(c)) {
            c = (c - 'a' + key[j % key_length]) % 26 + 'a';
            ciphertext[i] = c;
        } else {
            ciphertext[i] = message[i];
        }
        j++;
    }
    ciphertext[message_length] = '\0';
}

void decrypt(char *ciphertext, char *key, char *message) {
    int ciphertext_length = strlen(ciphertext);
    int key_length = strlen(key);
    int j = 0;
    for (int i = 0; i < ciphertext_length; i++) {
        char c = tolower(ciphertext[i]);
        if (isalpha(c)) {
            c = (c - 'a' + key[j % key_length]) % 26 + 'a';
            message[i] = c;
        } else {
            message[i] = ciphertext[i];
        }
        j++;
    }
    message[ciphertext_length] = '\0';
}

int main() {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    char ciphertext[MAX_MESSAGE_LENGTH];

    generate_key(key, MAX_KEY_LENGTH);

    printf("Enter message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    encrypt(message, key, ciphertext);

    printf("Encrypted message: %s\n", ciphertext);

    printf("Enter encrypted message to decrypt: ");
    fgets(ciphertext, MAX_MESSAGE_LENGTH, stdin);
    decrypt(ciphertext, key, message);

    printf("Decrypted message: %s\n", message);

    return 0;
}