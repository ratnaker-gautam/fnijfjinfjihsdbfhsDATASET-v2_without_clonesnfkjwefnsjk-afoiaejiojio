//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_KEY_LENGTH 16

void generate_key(char *key) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    int charset_length = strlen(charset);
    int key_length = rand() % MAX_KEY_LENGTH + 1;

    for (int i = 0; i < key_length; i++) {
        key[i] = charset[rand() % charset_length];
    }

    key[key_length] = '\0';
}

void encrypt(char *message, char *key) {
    int message_length = strlen(message);
    int key_length = strlen(key);

    for (int i = 0; i < message_length; i++) {
        char ch = tolower(message[i]);

        if (isalpha(ch)) {
            int shift = (int)key[i % key_length] - 97;

            if (isupper(ch)) {
                ch = (ch - 65 + shift) % 26 + 65;
            } else {
                ch = (ch - 97 + shift) % 26 + 97;
            }
        }

        message[i] = ch;
    }
}

void decrypt(char *message, char *key) {
    int message_length = strlen(message);
    int key_length = strlen(key);

    for (int i = 0; i < message_length; i++) {
        char ch = tolower(message[i]);

        if (isalpha(ch)) {
            int shift = (int)key[i % key_length] - 97;

            if (isupper(ch)) {
                ch = (ch - 65 - shift + 26) % 26 + 65;
            } else {
                ch = (ch - 97 - shift + 26) % 26 + 97;
            }
        }

        message[i] = ch;
    }
}

int main() {
    char message[] = "This is a secret message.";
    char key[MAX_KEY_LENGTH];

    generate_key(key);

    printf("Message: %s\n", message);
    printf("Key: %s\n", key);

    encrypt(message, key);
    printf("Encrypted message: %s\n", message);

    decrypt(message, key);
    printf("Decrypted message: %s\n", message);

    return 0;
}