//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 32
#define MAX_MESSAGE_LENGTH 1024

// Function to generate a random key
void generate_key(char *key) {
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[MAX_KEY_LENGTH - 1] = '\0';
}

// Function to encrypt the message using the given key
void encrypt(char *message, char *key) {
    for (int i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            message[i] = (message[i] - 'A' + (key[i % MAX_KEY_LENGTH] - 'A')) % 26 + 'A';
        }
    }
}

// Function to decrypt the message using the given key
void decrypt(char *message, char *key) {
    for (int i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            message[i] = (message[i] - 'A' + (key[i % MAX_KEY_LENGTH] - 'A' + 26)) % 26 + 'A';
        }
    }
}

int main() {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];

    // Generate a random key
    generate_key(key);

    // Get the message from the user
    printf("Enter the message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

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