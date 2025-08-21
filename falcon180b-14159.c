//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 64
#define MAX_MESSAGE_LENGTH 1024
#define ALPHABET_LENGTH 26

// Function to encrypt the message
void encrypt(char message[], char key[]) {
    int message_length = strlen(message);
    int key_length = strlen(key);

    // Shift the message by the key
    for (int i = 0; i < message_length; i++) {
        char c = toupper(message[i]);
        if (isalpha(c)) {
            int index = (int)c - 65;
            if (index >= 0 && index < ALPHABET_LENGTH) {
                int new_index = (index + key_length) % ALPHABET_LENGTH;
                message[i] = (char)((int)'A' + new_index);
            }
        }
    }
}

// Function to decrypt the message
void decrypt(char message[], char key[]) {
    int message_length = strlen(message);
    int key_length = strlen(key);

    // Shift the message back by the key
    for (int i = 0; i < message_length; i++) {
        char c = toupper(message[i]);
        if (isalpha(c)) {
            int index = (int)c - 65;
            if (index >= 0 && index < ALPHABET_LENGTH) {
                int new_index = (index - key_length + ALPHABET_LENGTH) % ALPHABET_LENGTH;
                message[i] = (char)((int)'A' + new_index);
            }
        }
    }
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];

    // Get the message from the user
    printf("Enter the message to be encrypted: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    // Get the key from the user
    printf("Enter the encryption key: ");
    fgets(key, MAX_KEY_LENGTH, stdin);

    // Encrypt the message
    encrypt(message, key);

    // Print the encrypted message
    printf("Encrypted message: %s\n", message);

    // Decrypt the message
    decrypt(message, key);

    // Print the decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}