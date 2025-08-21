//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

// Function to generate a random key
void generate_key(char key[MAX_KEY_LENGTH]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[MAX_KEY_LENGTH - 1] = '\0';
}

// Function to encrypt the message using the key
void encrypt_message(char message[MAX_MESSAGE_LENGTH], char key[MAX_KEY_LENGTH]) {
    int message_length = strlen(message);
    int key_length = strlen(key);

    for (int i = 0; i < message_length; i++) {
        message[i] = message[i] + key[i % key_length];
    }
}

// Function to decrypt the message using the key
void decrypt_message(char message[MAX_MESSAGE_LENGTH], char key[MAX_KEY_LENGTH]) {
    int message_length = strlen(message);
    int key_length = strlen(key);

    for (int i = 0; i < message_length; i++) {
        message[i] = message[i] - key[i % key_length];
    }
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];

    // Get the message from the user
    printf("Enter the message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    // Generate a random key
    generate_key(key);

    // Encrypt the message using the key
    encrypt_message(message, key);

    // Print the encrypted message
    printf("Encrypted message: %s\n", message);

    // Decrypt the message using the key
    decrypt_message(message, key);

    // Print the decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}