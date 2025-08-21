//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 256
#define MAX_MESSAGE_SIZE 1024

// Function to generate a random key of length key_size
void generate_key(char *key, int key_size)
{
    // Initialize the key with random characters
    for (int i = 0; i < key_size; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

// Function to encrypt a message using the Caesar cipher
void encrypt_message(char *message, char *key, int key_size)
{
    // Initialize the encrypted message with the same length as the original message
    char encrypted_message[MAX_MESSAGE_SIZE];
    strcpy(encrypted_message, message);

    // Loop through each character in the message
    for (int i = 0; i < strlen(message); i++) {
        // Check if the character is a letter
        if (isalpha(message[i])) {
            // Shift the character by the key value and wrap around if necessary
            message[i] = (message[i] - 'a' + key[i % key_size]) % 26 + 'a';
        }
    }
}

// Function to decrypt a message using the Caesar cipher
void decrypt_message(char *message, char *key, int key_size)
{
    // Initialize the decrypted message with the same length as the encrypted message
    char decrypted_message[MAX_MESSAGE_SIZE];
    strcpy(decrypted_message, message);

    // Loop through each character in the message
    for (int i = 0; i < strlen(message); i++) {
        // Check if the character is a letter
        if (isalpha(message[i])) {
            // Shift the character back by the key value and wrap around if necessary
            message[i] = (message[i] - 'a' - key[i % key_size] + 26) % 26 + 'a';
        }
    }
}

int main()
{
    // Generate a random key of length 256
    char key[MAX_KEY_SIZE];
    generate_key(key, MAX_KEY_SIZE);

    // Prompt the user to enter a message
    printf("Enter a message to encrypt: ");
    char message[MAX_MESSAGE_SIZE];
    fgets(message, MAX_MESSAGE_SIZE, stdin);

    // Encrypt the message using the Caesar cipher
    encrypt_message(message, key, MAX_KEY_SIZE);

    // Print the encrypted message
    printf("Encrypted message: %s\n", message);

    // Decrypt the message using the same key
    decrypt_message(message, key, MAX_KEY_SIZE);

    // Print the decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}