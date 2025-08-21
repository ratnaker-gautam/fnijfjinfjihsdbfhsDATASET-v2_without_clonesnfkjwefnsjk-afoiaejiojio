//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <stdint.h>

#define MAX_MESSAGE_LENGTH 50
#define MAX_KEY_LENGTH 20

// Define a struct to hold the message and key
typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
} message_t;

// Function to encrypt the message
void encrypt(message_t *message) {
    int i, j, k;
    char c, d;

    // Step 1: Reverse the message
    for (i = 0; i < strlen(message->message); i++) {
        message->message[i] = message->message[strlen(message->message) - i - 1];
    }

    // Step 2: Shift the letters by the key
    for (i = 0; i < strlen(message->key); i++) {
        c = message->key[i];
        d = message->message[i];
        message->message[i] = (d + (c - 'A')) % 26 + 'A';
    }

    // Step 3: Reverse the message again
    for (i = 0; i < strlen(message->message); i++) {
        message->message[i] = message->message[strlen(message->message) - i - 1];
    }
}

// Function to decrypt the message
void decrypt(message_t *message) {
    int i, j, k;
    char c, d;

    // Step 1: Reverse the message
    for (i = 0; i < strlen(message->message); i++) {
        message->message[i] = message->message[strlen(message->message) - i - 1];
    }

    // Step 2: Shift the letters by the key (in reverse)
    for (i = 0; i < strlen(message->key); i++) {
        c = message->key[i];
        d = message->message[i];
        message->message[i] = (d - (c - 'A')) % 26 + 'A';
    }

    // Step 3: Reverse the message again
    for (i = 0; i < strlen(message->message); i++) {
        message->message[i] = message->message[strlen(message->message) - i - 1];
    }
}

int main() {
    message_t message;
    char encrypted_message[MAX_MESSAGE_LENGTH];

    // Set the message and key
    strcpy(message.message, "Hello, world!");
    strcpy(message.key, "qwerty");

    // Encrypt the message
    encrypt(&message);

    // Print the encrypted message
    printf("Encrypted message: %s\n", encrypted_message);

    // Decrypt the message
    decrypt(&message);

    // Print the decrypted message
    printf("Decrypted message: %s\n", message.message);

    return 0;
}