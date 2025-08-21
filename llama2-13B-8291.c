//LLAMA2-13B DATASET v1.0 Category: Modern Encryption ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MESSAGE_LENGTH 1024
#define MAX_KEY_LENGTH 8

// Structure to hold the message and key
typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
} message_t;

// Function to encrypt the message
void encrypt(message_t *message) {
    int i, j;
    for (i = 0; i < strlen(message->message); i++) {
        // Shift the character by the key value
        j = (message->key[0] - 'A') + (message->message[i] - 'A');
        if (j > 'Z') {
            j = j - 'A';
        }
        message->message[i] = j + 'A';
    }
}

// Function to decrypt the message
void decrypt(message_t *message) {
    int i, j;
    for (i = 0; i < strlen(message->message); i++) {
        // Shift the character by the key value in reverse
        j = (message->key[0] - 'A') + (message->message[i] - 'A');
        if (j > 'Z') {
            j = j - 'A';
        }
        message->message[i] = j - 'A';
    }
}

int main() {
    // Create a message and key
    message_t message = {"This is a secret message"};
    message.key[0] = 'E';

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