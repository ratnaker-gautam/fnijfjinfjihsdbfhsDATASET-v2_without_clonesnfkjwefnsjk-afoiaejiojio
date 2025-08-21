//Falcon-180B DATASET v1.0 Category: Encryption ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 64
#define MAX_MESSAGE_SIZE 1024

void encrypt_message(char* message, char* key) {
    int message_length = strlen(message);
    int key_length = strlen(key);
    int j = 0;
    for (int i = 0; i < message_length; i++) {
        char c = tolower(message[i]);
        if (isalpha(c)) {
            if (j >= key_length) {
                j = 0;
            }
            char k = tolower(key[j]);
            if (isalpha(k)) {
                c = (c - k + 26) % 26 + 'a';
            } else {
                c = k;
            }
            j++;
        }
        message[i] = c;
    }
}

void decrypt_message(char* message, char* key) {
    int message_length = strlen(message);
    int key_length = strlen(key);
    int j = 0;
    for (int i = 0; i < message_length; i++) {
        char c = tolower(message[i]);
        if (isalpha(c)) {
            if (j >= key_length) {
                j = 0;
            }
            char k = tolower(key[j]);
            if (isalpha(k)) {
                c = (c - k + 26) % 26 + 'a';
            } else {
                c = k;
            }
            j++;
        }
        message[i] = c;
    }
}

int main() {
    char message[MAX_MESSAGE_SIZE];
    char key[MAX_KEY_SIZE];

    // Get the message from the user
    printf("Enter the message to encrypt: ");
    fgets(message, MAX_MESSAGE_SIZE, stdin);

    // Get the encryption key from the user
    printf("Enter the encryption key: ");
    fgets(key, MAX_KEY_SIZE, stdin);

    // Encrypt the message
    encrypt_message(message, key);

    // Print the encrypted message
    printf("Encrypted message: %s\n", message);

    // Decrypt the message
    decrypt_message(message, key);

    // Print the decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}