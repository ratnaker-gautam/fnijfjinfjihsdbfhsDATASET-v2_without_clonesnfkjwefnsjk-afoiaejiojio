//Falcon-180B DATASET v1.0 Category: Encryption ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 16
#define MAX_MESSAGE_LENGTH 1000

void generate_key(char *key, int key_length) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    int charset_length = strlen(charset);

    for (int i = 0; i < key_length; i++) {
        key[i] = charset[rand() % charset_length];
    }
}

void encrypt(char *message, char *key) {
    int message_length = strlen(message);
    char encrypted_message[MAX_MESSAGE_LENGTH];

    for (int i = 0; i < message_length; i++) {
        encrypted_message[i] = message[i] ^ key[i % strlen(key)];
    }

    printf("Encrypted message: %s\n", encrypted_message);
}

void decrypt(char *encrypted_message, char *key) {
    int encrypted_message_length = strlen(encrypted_message);
    char decrypted_message[MAX_MESSAGE_LENGTH];

    for (int i = 0; i < encrypted_message_length; i++) {
        decrypted_message[i] = encrypted_message[i] ^ key[i % strlen(key)];
    }

    printf("Decrypted message: %s\n", decrypted_message);
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];

    printf("Enter a message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    generate_key(key, MAX_KEY_LENGTH);

    printf("Key: %s\n", key);
    encrypt(message, key);
    decrypt(message, key);

    return 0;
}