//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000
#define ALPHABET_LENGTH 26

void encrypt(char *key, char *message) {
    int key_length = strlen(key);
    int message_length = strlen(message);
    int encrypted_length = message_length + 1;

    char *encrypted_message = malloc(encrypted_length * sizeof(char));
    int encrypted_index = 0;

    for (int i = 0; i < message_length; i++) {
        char c = tolower(message[i]);
        if (isalpha(c)) {
            int index = c - 'a';
            int key_index = (index + key_index) % ALPHABET_LENGTH;
            encrypted_message[encrypted_index++] = 'a' + key_index;
        } else {
            encrypted_message[encrypted_index++] = c;
        }
    }

    encrypted_message[encrypted_index] = '\0';

    printf("Encrypted message: %s\n", encrypted_message);
}

void decrypt(char *key, char *encrypted_message) {
    int key_length = strlen(key);
    int encrypted_length = strlen(encrypted_message);
    int decrypted_length = encrypted_length - 1;

    char *decrypted_message = malloc(decrypted_length * sizeof(char));
    int decrypted_index = 0;

    for (int i = 0; i < encrypted_length; i++) {
        char c = tolower(encrypted_message[i]);
        if (isalpha(c)) {
            int index = c - 'a';
            int key_index = (index - key_index + ALPHABET_LENGTH) % ALPHABET_LENGTH;
            decrypted_message[decrypted_index++] = 'a' + key_index;
        } else {
            decrypted_message[decrypted_index++] = c;
        }
    }

    decrypted_message[decrypted_index] = '\0';

    printf("Decrypted message: %s\n", decrypted_message);
}

int main() {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];

    printf("Enter the encryption key: ");
    scanf("%s", key);

    printf("Enter the message to encrypt: ");
    scanf("%s", message);

    encrypt(key, message);
    decrypt(key, message);

    return 0;
}