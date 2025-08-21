//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 16
#define MAX_MESSAGE_LENGTH 1024
#define MAX_ENCRYPTED_MESSAGE_LENGTH (MAX_MESSAGE_LENGTH + 16)

// Function to encrypt the message using the key
void encrypt(char* message, char* key) {
    int i, j;
    char encrypted[MAX_ENCRYPTED_MESSAGE_LENGTH];

    // Initialize the encrypted message with the message
    strcpy(encrypted, message);

    // Encrypt the message using the key
    for (i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            message[i] = toupper(message[i]);
        }

        int key_index = (int)message[i] - 65;
        if (key_index < 0) {
            key_index = 26 + key_index;
        }

        encrypted[i] = (char)((int)message[i] + key_index % 26 + 65);
    }

    printf("Encrypted message: %s\n", encrypted);
}

// Function to decrypt the message using the key
void decrypt(char* encrypted_message, char* key) {
    int i, j;
    char decrypted[MAX_ENCRYPTED_MESSAGE_LENGTH];

    // Initialize the decrypted message with the encrypted message
    strcpy(decrypted, encrypted_message);

    // Decrypt the message using the key
    for (i = 0; i < strlen(encrypted_message); i++) {
        if (isalpha(encrypted_message[i])) {
            encrypted_message[i] = toupper(encrypted_message[i]);
        }

        int key_index = (int)encrypted_message[i] - 65;
        if (key_index < 0) {
            key_index = 26 + key_index;
        }

        decrypted[i] = (char)((int)encrypted_message[i] - key_index % 26 - 65);
    }

    printf("Decrypted message: %s\n", decrypted);
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];

    // Get the message from the user
    printf("Enter the message: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    // Get the key from the user
    printf("Enter the key: ");
    fgets(key, MAX_KEY_LENGTH, stdin);

    // Remove the newline characters from the message and key
    message[strcspn(message, "\n")] = '\0';
    key[strcspn(key, "\n")] = '\0';

    // Encrypt the message using the key
    encrypt(message, key);

    // Decrypt the encrypted message using the key
    decrypt(message, key);

    return 0;
}