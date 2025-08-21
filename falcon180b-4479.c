//Falcon-180B DATASET v1.0 Category: Encryption ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

// Function to generate a random key
void generate_key(char key[], int key_length) {
    for (int i = 0; i < key_length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[key_length] = '\0';
}

// Function to encrypt the message using the key
void encrypt_message(char message[], char key[], char encrypted_message[]) {
    int message_length = strlen(message);
    int key_length = strlen(key);

    for (int i = 0; i < message_length; i++) {
        if (isalpha(message[i])) {
            int alphabet_index = tolower(message[i]) - 'a';
            int key_index = tolower(key[i % key_length]) - 'a';
            encrypted_message[i] = 'a' + ((alphabet_index + key_index) % 26);
        } else {
            encrypted_message[i] = message[i];
        }
    }
    encrypted_message[message_length] = '\0';
}

// Function to decrypt the message using the key
void decrypt_message(char encrypted_message[], char key[], char decrypted_message[]) {
    int encrypted_message_length = strlen(encrypted_message);
    int key_length = strlen(key);

    for (int i = 0; i < encrypted_message_length; i++) {
        if (isalpha(encrypted_message[i])) {
            int alphabet_index = tolower(encrypted_message[i]) - 'a';
            int key_index = tolower(key[i % key_length]) - 'a';
            decrypted_message[i] = 'a' + ((alphabet_index - key_index + 26) % 26);
        } else {
            decrypted_message[i] = encrypted_message[i];
        }
    }
    decrypted_message[encrypted_message_length] = '\0';
}

// Main function
int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
    char encrypted_message[MAX_MESSAGE_LENGTH];
    char decrypted_message[MAX_MESSAGE_LENGTH];

    // Get the message from the user
    printf("Enter the message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    // Remove the newline character from the message
    message[strcspn(message, "\n")] = '\0';

    // Generate a random key
    generate_key(key, strlen(message));

    // Encrypt the message using the key
    encrypt_message(message, key, encrypted_message);

    // Decrypt the message using the key
    decrypt_message(encrypted_message, key, decrypted_message);

    // Print the original message and the encrypted and decrypted messages
    printf("Original message: %s\n", message);
    printf("Encrypted message: %s\n", encrypted_message);
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}