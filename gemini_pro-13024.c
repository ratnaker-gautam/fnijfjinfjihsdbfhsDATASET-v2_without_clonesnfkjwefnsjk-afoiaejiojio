//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the alphabet
#define ALPHABET_SIZE 26

// Create an encryption key
char key[ALPHABET_SIZE];

// Function to generate a random encryption key
void generateKey() {
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        key[i] = 'a' + rand() % 26;
    }
}

// Function to encrypt a message
char* encrypt(char* message) {
    // Allocate memory for the encrypted message
    char* encryptedMessage = malloc(strlen(message) + 1);

    // Encrypt the message
    for (int i = 0; i < strlen(message); i++) {
        int index = message[i] - 'a';
        encryptedMessage[i] = key[index];
    }

    // Terminate the encrypted message
    encryptedMessage[strlen(message)] = '\0';

    // Return the encrypted message
    return encryptedMessage;
}

// Function to decrypt a message
char* decrypt(char* message) {
    // Allocate memory for the decrypted message
    char* decryptedMessage = malloc(strlen(message) + 1);

    // Decrypt the message
    for (int i = 0; i < strlen(message); i++) {
        int index = 0;
        while (key[index] != message[i]) {
            index++;
        }
        decryptedMessage[i] = 'a' + index;
    }

    // Terminate the decrypted message
    decryptedMessage[strlen(message)] = '\0';

    // Return the decrypted message
    return decryptedMessage;
}

// Main function
int main() {
    // Generate an encryption key
    generateKey();

    // Get the message to be encrypted
    char message[100];
    printf("Enter the message to be encrypted: ");
    scanf("%s", message);

    // Encrypt the message
    char* encryptedMessage = encrypt(message);

    // Print the encrypted message
    printf("Encrypted message: %s\n", encryptedMessage);

    // Decrypt the message
    char* decryptedMessage = decrypt(encryptedMessage);

    // Print the decrypted message
    printf("Decrypted message: %s\n", decryptedMessage);

    // Free the allocated memory
    free(encryptedMessage);
    free(decryptedMessage);

    return 0;
}