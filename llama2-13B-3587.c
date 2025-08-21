//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MESSAGE_LENGTH 256
#define MAX_KEY_LENGTH 32

// Define a struct to hold the message and key
typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
} message_t;

// Function to encrypt the message
void encrypt(message_t *message) {
    // Step 1: Initialize the encryption key
    char key[MAX_KEY_LENGTH];
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = (char)rand() % 26 + 'A';
    }

    // Step 2: Encrypt the message
    for (int i = 0; i < strlen(message->message); i++) {
        char c = message->message[i];
        int index = (int)c - (int)key[i % strlen(key)];
        message->message[i] = (char)('A' + index % 26);
    }
}

// Function to decrypt the message
void decrypt(message_t *message) {
    // Step 1: Initialize the encryption key
    char key[MAX_KEY_LENGTH];
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = (char)rand() % 26 + 'A';
    }

    // Step 2: Decrypt the message
    for (int i = 0; i < strlen(message->message); i++) {
        char c = message->message[i];
        int index = (int)c - (int)key[i % strlen(key)];
        message->message[i] = (char)('A' + (index % 26) - key[i % strlen(key)]);
    }
}

int main() {
    // Create a message and encryption key
    message_t message = {"Hello, World!"};
    char key[] = {"secret"};

    // Encrypt the message
    encrypt(&message);

    // Print the encrypted message
    printf("%s\n", message.message);

    // Decrypt the message
    decrypt(&message);

    // Print the decrypted message
    printf("%s\n", message.message);

    return 0;
}