//Falcon-180B DATASET v1.0 Category: Encryption ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 16
#define MAX_MESSAGE_LENGTH 1000

void generate_key(char *key, int key_length) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    int i;

    for (i = 0; i < key_length; i++) {
        key[i] = charset[rand() % strlen(charset)];
    }

    key[key_length] = '\0';
}

void encrypt_message(char *message, char *key) {
    int i, j, key_index;

    for (i = 0, j = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            message[i] = toupper(message[i]);
        }

        key_index = (int)tolower(message[i]) - 'a';
        message[i] = (char)(((int)toupper(message[i]) - 'A' + key_index) % 26 + 'A');
    }
}

void decrypt_message(char *message, char *key) {
    int i, j, key_index;

    for (i = 0, j = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            message[i] = toupper(message[i]);
        }

        key_index = (int)tolower(message[i]) - 'a';
        message[i] = (char)(((int)toupper(message[i]) - 'A' - key_index + 26) % 26 + 'A');
    }
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];

    printf("Enter a message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    generate_key(key, strlen(message));

    encrypt_message(message, key);

    printf("Encrypted message: %s\n", message);

    printf("Enter the encrypted message: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    decrypt_message(message, key);

    printf("Decrypted message: %s\n", message);

    return 0;
}