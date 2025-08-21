//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>

#define MAX_LENGTH 100
#define KEY_LENGTH 16

void generate_key() {
    char key[KEY_LENGTH];
    srand(time(NULL));
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }
    printf("Generated key: %s\n", key);
}

void encrypt(char* message, char* key) {
    int message_length = strlen(message);
    char encrypted_message[message_length + 1];
    encrypted_message[message_length] = '\0';

    int key_index = 0;
    for (int i = 0; i < message_length; i++) {
        char c = tolower(message[i]);
        if (isalpha(c)) {
            encrypted_message[i] = (c + key[key_index % KEY_LENGTH]) % 26 + 'a';
            key_index++;
        } else {
            encrypted_message[i] = c;
        }
    }

    printf("Encrypted message: %s\n", encrypted_message);
}

void decrypt(char* encrypted_message, char* key) {
    int encrypted_length = strlen(encrypted_message);
    char decrypted_message[encrypted_length + 1];
    decrypted_message[encrypted_length] = '\0';

    int key_index = 0;
    for (int i = 0; i < encrypted_length; i++) {
        char c = encrypted_message[i];
        if (isalpha(c)) {
            decrypted_message[i] = (c - key[key_index % KEY_LENGTH] + 26) % 26 + 'a';
            key_index++;
        } else {
            decrypted_message[i] = c;
        }
    }

    printf("Decrypted message: %s\n", decrypted_message);
}

int main() {
    char message[MAX_LENGTH];
    char encrypted_message[MAX_LENGTH];
    char key[KEY_LENGTH];

    printf("Enter message to encrypt: ");
    fgets(message, MAX_LENGTH, stdin);

    printf("Enter encryption key: ");
    fgets(key, KEY_LENGTH, stdin);

    encrypt(message, key);
    decrypt(encrypted_message, key);

    return 0;
}