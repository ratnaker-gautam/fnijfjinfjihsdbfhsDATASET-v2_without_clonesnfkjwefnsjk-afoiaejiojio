//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 32
#define MAX_MESSAGE_LENGTH 1024

void generate_key(char* key, int key_length) {
    for (int i = 0; i < key_length; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

void encrypt(char* message, char* key, char* encrypted_message) {
    int message_length = strlen(message);
    int key_length = strlen(key);
    int j = 0;

    for (int i = 0; i < message_length; i++) {
        char c = tolower(message[i]);
        if (c >= 'a' && c <= 'z') {
            encrypted_message[i] = ((c - 'a' + key_length) % key_length) + 'a';
        } else {
            encrypted_message[i] = message[i];
        }
    }
}

void decrypt(char* encrypted_message, char* key, char* decrypted_message) {
    int encrypted_message_length = strlen(encrypted_message);
    int key_length = strlen(key);
    int j = 0;

    for (int i = 0; i < encrypted_message_length; i++) {
        char c = tolower(encrypted_message[i]);
        if (c >= 'a' && c <= 'z') {
            decrypted_message[i] = ((c - 'a' - key_length + 26) % 26) + 'a';
        } else {
            decrypted_message[i] = encrypted_message[i];
        }
    }
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
    char encrypted_message[MAX_MESSAGE_LENGTH];
    char decrypted_message[MAX_MESSAGE_LENGTH];

    printf("Enter message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    message[strcspn(message, "\n")] = '\0';

    generate_key(key, strlen(message));
    encrypt(message, key, encrypted_message);

    printf("Encrypted message: %s\n", encrypted_message);

    decrypt(encrypted_message, key, decrypted_message);
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}