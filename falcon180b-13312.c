//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 256
#define MAX_MESSAGE_LENGTH 1000

void generate_key(char *key, int key_length) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    int charset_length = strlen(charset);

    for (int i = 0; i < key_length; i++) {
        key[i] = charset[rand() % charset_length];
    }
}

void encrypt(char *message, char *key, int key_length, char *ciphertext) {
    int message_length = strlen(message);
    int key_index = 0;

    for (int i = 0; i < message_length; i++) {
        char c = toupper(message[i]);

        if (isalpha(c)) {
            c = (c - 'A' + key_index) % 26 + 'A';
        } else {
            c = message[i];
        }

        ciphertext[i] = c;

        key_index++;
        if (key_index == key_length) {
            key_index = 0;
        }
    }
}

void decrypt(char *ciphertext, char *key, int key_length, char *message) {
    int ciphertext_length = strlen(ciphertext);
    int key_index = 0;

    for (int i = 0; i < ciphertext_length; i++) {
        char c = ciphertext[i];

        if (isalpha(c)) {
            c = (c - 'A' - key_index + 26) % 26 + 'A';
        }

        message[i] = c;

        key_index++;
        if (key_index == key_length) {
            key_index = 0;
        }
    }
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
    char ciphertext[MAX_MESSAGE_LENGTH];

    printf("Enter a message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    generate_key(key, strlen(message));

    encrypt(message, key, strlen(key), ciphertext);

    printf("Encrypted message: %s\n", ciphertext);

    char decrypted_message[MAX_MESSAGE_LENGTH];

    decrypt(ciphertext, key, strlen(key), decrypted_message);

    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}