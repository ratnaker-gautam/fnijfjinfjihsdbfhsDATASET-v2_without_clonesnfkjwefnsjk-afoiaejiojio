//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

int main() {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    char encrypted_message[MAX_MESSAGE_LENGTH];
    char decrypted_message[MAX_MESSAGE_LENGTH];
    int key_length, message_length;

    printf("Enter the message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    message_length = strlen(message);

    printf("Enter the encryption key: ");
    fgets(key, MAX_KEY_LENGTH, stdin);
    key_length = strlen(key);

    if (key_length > message_length) {
        printf("Error: Key is longer than message.\n");
        return 1;
    }

    encrypt_message(message, key, encrypted_message);
    printf("Encrypted message: %s\n", encrypted_message);

    decrypt_message(encrypted_message, key, decrypted_message);
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}

void encrypt_message(char *message, char *key, char *encrypted_message) {
    int i, j, key_index = 0;

    for (i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                encrypted_message[i] = 'A' + (message[i] - 'A' + key[key_index] - 'A') % 26;
            } else {
                encrypted_message[i] = 'a' + (message[i] - 'a' + key[key_index] - 'a') % 26;
            }
        } else {
            encrypted_message[i] = message[i];
        }

        key_index = (key_index + 1) % strlen(key);
    }
}

void decrypt_message(char *encrypted_message, char *key, char *decrypted_message) {
    int i, j, key_index = 0;

    for (i = 0; i < strlen(encrypted_message); i++) {
        if (isalpha(encrypted_message[i])) {
            if (isupper(encrypted_message[i])) {
                decrypted_message[i] = 'A' + (encrypted_message[i] - 'A' - key[key_index] + 26) % 26;
            } else {
                decrypted_message[i] = 'a' + (encrypted_message[i] - 'a' - key[key_index] + 26) % 26;
            }
        } else {
            decrypted_message[i] = encrypted_message[i];
        }

        key_index = (key_index + 1) % strlen(key);
    }
}