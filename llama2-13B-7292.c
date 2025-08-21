//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MESSAGE_LENGTH 1024
#define MAX_KEY_LENGTH 32

// Define a struct to store the message and key
typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
} message_t;

// Function to encrypt the message
void encrypt(message_t *message) {
    int i, j;
    char encrypted_char;

    // Generate a random key if one is not provided
    if (message->key[0] == '\0') {
        srand(time(NULL));
        for (i = 0; i < MAX_KEY_LENGTH; i++) {
            message->key[i] = (char)rand() % 26 + 'A';
        }
    }

    // Encrypt the message
    for (i = 0; i < strlen(message->message); i++) {
        encrypted_char = message->message[i];

        // Shift the character by the key index
        for (j = 0; j < strlen(message->key); j++) {
            if (message->key[j] == encrypted_char) {
                encrypted_char = message->message[i + j];
                break;
            }
        }

        // If the character is not found in the key, substitute it with a random character
        if (j == strlen(message->key)) {
            encrypted_char = (char)rand() % 26 + 'A';
        }

        message->message[i] = encrypted_char;
    }
}

// Function to decrypt the message
void decrypt(message_t *message) {
    int i, j;
    char decrypted_char;

    // Generate a random key if one is not provided
    if (message->key[0] == '\0') {
        srand(time(NULL));
        for (i = 0; i < MAX_KEY_LENGTH; i++) {
            message->key[i] = (char)rand() % 26 + 'A';
        }
    }

    // Decrypt the message
    for (i = 0; i < strlen(message->message); i++) {
        decrypted_char = message->message[i];

        // Shift the character by the key index
        for (j = 0; j < strlen(message->key); j++) {
            if (message->key[j] == decrypted_char) {
                decrypted_char = message->message[i - j];
                break;
            }
        }

        // If the character is not found in the key, substitute it with a random character
        if (j == strlen(message->key)) {
            decrypted_char = (char)rand() % 26 + 'A';
        }

        message->message[i] = decrypted_char;
    }
}

int main() {
    message_t message;

    // Prompt the user for the message and key
    printf("Enter a message (max %d characters): ", MAX_MESSAGE_LENGTH);
    fgets(message.message, MAX_MESSAGE_LENGTH, stdin);

    printf("Enter a key (max %d characters): ", MAX_KEY_LENGTH);
    fgets(message.key, MAX_KEY_LENGTH, stdin);

    // Encrypt the message
    encrypt(&message);

    // Print the encrypted message
    printf("Encrypted message: %s\n", message.message);

    // Decrypt the message
    decrypt(&message);

    // Print the decrypted message
    printf("Decrypted message: %s\n", message.message);

    return 0;
}