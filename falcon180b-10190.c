//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

void generate_key(char *key, int length) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    int i;
    for (i = 0; i < length; i++) {
        key[i] = charset[rand() % strlen(charset)];
    }
    key[length] = '\0';
}

void encrypt_message(char *message, int message_length, char *key) {
    int i, j;
    for (i = 0, j = 0; i < message_length; i++) {
        if (isalpha(message[i])) {
            message[i] = (message[i] - 'A' + (key[j] - 'A')) % 26 + 'A';
            j = (j + 1) % strlen(key);
        }
    }
}

void decrypt_message(char *message, int message_length, char *key) {
    int i, j;
    for (i = 0, j = 0; i < message_length; i++) {
        if (isalpha(message[i])) {
            message[i] = (message[i] - 'A' - (key[j] - 'A' + 26)) % 26 + 'A';
            j = (j + 1) % strlen(key);
        }
    }
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
    int message_length, key_length;

    printf("Enter a message: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    message_length = strlen(message);

    printf("Enter a key: ");
    fgets(key, MAX_KEY_LENGTH, stdin);
    key_length = strlen(key);

    if (key_length < 1 || key_length > MAX_KEY_LENGTH) {
        printf("Invalid key length.\n");
        return 1;
    }

    if (message_length < 1 || message_length > MAX_MESSAGE_LENGTH) {
        printf("Invalid message length.\n");
        return 1;
    }

    generate_key(key, key_length);

    encrypt_message(message, message_length, key);
    printf("Encrypted message: %s\n", message);

    decrypt_message(message, message_length, key);
    printf("Decrypted message: %s\n", message);

    return 0;
}