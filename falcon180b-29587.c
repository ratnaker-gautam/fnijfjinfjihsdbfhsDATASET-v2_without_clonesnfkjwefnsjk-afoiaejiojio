//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 128
#define MAX_MESSAGE_LENGTH 1024

// Function to generate a random key of length 'key_length'
void generate_key(char* key, int key_length) {
    for (int i = 0; i < key_length; i++) {
        key[i] = (char)rand() % 256;
    }
}

// Function to encrypt the message using the key
void encrypt_message(char* message, char* key, int key_length) {
    for (int i = 0; i < strlen(message); i++) {
        message[i] ^= key[i % key_length];
    }
}

// Function to decrypt the message using the key
void decrypt_message(char* message, char* key, int key_length) {
    for (int i = 0; i < strlen(message); i++) {
        message[i] ^= key[i % key_length];
    }
}

int main() {
    // Generate a random key of length 128
    char key[MAX_KEY_LENGTH];
    generate_key(key, MAX_KEY_LENGTH);

    // Get the message from the user
    char message[MAX_MESSAGE_LENGTH];
    printf("Enter the message to encrypt: ");
    scanf("%s", message);

    // Encrypt the message using the key
    encrypt_message(message, key, MAX_KEY_LENGTH);

    // Print the encrypted message
    printf("Encrypted message: %s\n", message);

    // Decrypt the encrypted message using the key
    decrypt_message(message, key, MAX_KEY_LENGTH);

    // Print the decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}