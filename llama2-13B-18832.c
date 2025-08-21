//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_LENGTH 16
#define MAX_MESSAGE_LENGTH 1024

// Define a structure to hold the message and key
typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    char key[KEY_LENGTH];
} message_t;

// Function to encrypt the message
void encrypt(message_t *message) {
    // Generate a random key
    srand(time(NULL));
    for (int i = 0; i < KEY_LENGTH; i++) {
        message->key[i] = rand() % 26 + 'a';
    }

    // Encrypt the message
    for (int i = 0; i < MAX_MESSAGE_LENGTH; i++) {
        message->message[i] = (message->message[i] + message->key[i % KEY_LENGTH]) % 26 + 'a';
    }
}

// Function to decrypt the message
void decrypt(message_t *message) {
    // Generate a random key
    srand(time(NULL));
    for (int i = 0; i < KEY_LENGTH; i++) {
        message->key[i] = rand() % 26 + 'a';
    }

    // Decrypt the message
    for (int i = 0; i < MAX_MESSAGE_LENGTH; i++) {
        message->message[i] = (message->message[i] - message->key[i % KEY_LENGTH]) % 26 + 'a';
    }
}

int main() {
    message_t message;

    // Initialize the message and key
    message.message[0] = 'H';
    message.message[1] = 'E';
    message.message[2] = 'L';
    message.message[3] = 'L';
    message.key[0] = 'h';
    message.key[1] = 'e';
    message.key[2] = 'l';
    message.key[3] = 'l';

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