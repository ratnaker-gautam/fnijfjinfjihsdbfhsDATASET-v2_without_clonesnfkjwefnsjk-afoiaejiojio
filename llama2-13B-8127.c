//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>

#define MAX_MESSAGE_LENGTH 1024
#define MAX_KEY_LENGTH 32

// Structure to hold the message and key
typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
} message_t;

// Function to encrypt the message
void encrypt(message_t *message) {
    // Convert the message and key to uppercase
    for (int i = 0; i < MAX_MESSAGE_LENGTH; i++) {
        message->message[i] = toupper(message->message[i]);
    }
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        message->key[i] = toupper(message->key[i]);
    }

    // Create a random key
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        message->key[i] = rand() % 26 + 'A';
    }

    // Encrypt the message
    for (int i = 0; i < MAX_MESSAGE_LENGTH; i++) {
        int index = (message->message[i] - 'A') + (message->key[i] - 'A');
        message->message[i] = (char)(index % 26 + 'A');
    }
}

// Function to decrypt the message
void decrypt(message_t *message) {
    // Convert the message and key to lowercase
    for (int i = 0; i < MAX_MESSAGE_LENGTH; i++) {
        message->message[i] = tolower(message->message[i]);
    }
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        message->key[i] = tolower(message->key[i]);
    }

    // Decrypt the message
    for (int i = 0; i < MAX_MESSAGE_LENGTH; i++) {
        int index = (message->message[i] - 'A') - (message->key[i] - 'A');
        message->message[i] = (char)(index % 26 + 'A');
    }
}

int main() {
    message_t message = {
        "Hello, World!",
        "hello"
    };

    encrypt(&message);
    printf("%s\n", message.message);

    decrypt(&message);
    printf("%s\n", message.message);

    return 0;
}