//Falcon-180B DATASET v1.0 Category: Encryption ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define KEY_SIZE 16

// Function to generate a random key
void generate_key(char* key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[KEY_SIZE] = '\0';
}

// Function to encrypt the message using the key
void encrypt(char* message, char* key) {
    int message_length = strlen(message);
    int key_index = 0;

    for (int i = 0; i < message_length; i++) {
        char c = tolower(message[i]);
        if (isalpha(c)) {
            c = (c - 'a' + key[key_index]) % 26 + 'a';
            message[i] = c;
            key_index = (key_index + 1) % KEY_SIZE;
        }
    }
}

// Function to decrypt the message using the key
void decrypt(char* message, char* key) {
    int message_length = strlen(message);
    int key_index = 0;

    for (int i = 0; i < message_length; i++) {
        char c = tolower(message[i]);
        if (isalpha(c)) {
            c = (c - 'a' - key[key_index]) % 26 + 'a';
            message[i] = c;
            key_index = (key_index + 1) % KEY_SIZE;
        }
    }
}

int main() {
    char message[1000];
    char key[KEY_SIZE + 1];

    // Get the message from the user
    printf("Enter the message to encrypt: ");
    fgets(message, sizeof(message), stdin);

    // Generate a random key
    generate_key(key);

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