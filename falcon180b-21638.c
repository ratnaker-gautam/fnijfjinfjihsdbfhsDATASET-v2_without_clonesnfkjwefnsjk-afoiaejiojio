//Falcon-180B DATASET v1.0 Category: Encryption ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

void generate_key(char* key, int key_length) {
    for (int i = 0; i < key_length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[key_length] = '\0';
}

void encrypt_message(char* message, char* key) {
    int message_length = strlen(message);
    int key_length = strlen(key);
    char encrypted_message[MAX_MESSAGE_LENGTH];
    int encrypted_message_length = 0;

    for (int i = 0; i < message_length; i++) {
        if (isalpha(message[i])) {
            char letter = tolower(message[i]);
            int key_index = (int)letter - 97;

            if (key_index >= 0 && key_index < key_length) {
                char key_letter = tolower(key[key_index]);
                encrypted_message[encrypted_message_length++] = (char)(((int)letter - 97 + (int)key_letter - 97) % 26 + 97);
            } else {
                encrypted_message[encrypted_message_length++] = letter;
            }
        } else {
            encrypted_message[encrypted_message_length++] = message[i];
        }
    }

    encrypted_message[encrypted_message_length] = '\0';
    strcpy(message, encrypted_message);
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];

    printf("Enter a message to encrypt (up to 1000 characters): ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    printf("Enter a key (up to 100 characters): ");
    fgets(key, MAX_KEY_LENGTH, stdin);

    generate_key(key, strlen(key));
    encrypt_message(message, key);

    printf("Encrypted message: %s\n", message);

    return 0;
}