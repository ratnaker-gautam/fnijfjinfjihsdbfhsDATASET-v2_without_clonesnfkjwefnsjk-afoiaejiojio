//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: funny
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000
#define ALPHABET_SIZE 26

void generate_key(char key[], int key_length) {
    for (int i = 0; i < key_length; i++) {
        key[i] = 'A' + rand() % ALPHABET_SIZE;
    }
}

void encrypt(char message[], char key[], int key_length, char encrypted_message[]) {
    for (int i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            encrypted_message[i] = 'A' + ((int)message[i] - 65 + (int)key[i % key_length] - 65) % ALPHABET_SIZE + 65;
        } else {
            encrypted_message[i] = message[i];
        }
    }
    encrypted_message[strlen(message)] = '\0';
}

void decrypt(char encrypted_message[], char key[], int key_length, char message[]) {
    for (int i = 0; i < strlen(encrypted_message); i++) {
        if (isalpha(encrypted_message[i])) {
            message[i] = 'A' + ((int)encrypted_message[i] - 65 - (int)key[i % key_length] + ALPHABET_SIZE) % ALPHABET_SIZE + 65;
        } else {
            message[i] = encrypted_message[i];
        }
    }
    message[strlen(encrypted_message)] = '\0';
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
    char encrypted_message[MAX_MESSAGE_LENGTH];
    char decrypted_message[MAX_MESSAGE_LENGTH];

    printf("Enter a message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    generate_key(key, strlen(message));

    encrypt(message, key, strlen(message), encrypted_message);

    printf("Encrypted message: %s\n", encrypted_message);

    decrypt(encrypted_message, key, strlen(message), decrypted_message);

    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}