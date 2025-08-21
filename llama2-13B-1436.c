//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: curious
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_MESSAGE_LENGTH 100
#define MAX_KEY_LENGTH 20

// Structure to hold the message and key
typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
} message_t;

// Function to encrypt the message
void encrypt(message_t *message) {
    // Generate a random key
    srand(time(NULL));
    char key[MAX_KEY_LENGTH];
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'A';
    }

    // Encrypt the message
    for (int i = 0; i < strlen(message->message); i++) {
        char c = message->message[i];
        int x = (c >= 'A' && c <= 'Z') ? (c - 'A') : (c + 'a' - 'A');
        message->message[i] = (char)(x + key[i % MAX_KEY_LENGTH]);
    }
}

// Function to decrypt the message
void decrypt(message_t *message) {
    // Generate a random key
    srand(time(NULL));
    char key[MAX_KEY_LENGTH];
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'A';
    }

    // Decrypt the message
    for (int i = 0; i < strlen(message->message); i++) {
        char c = message->message[i];
        int x = (c >= 'A' && c <= 'Z') ? (c - 'A') : (c + 'a' - 'A');
        message->message[i] = (char)(x - key[i % MAX_KEY_LENGTH]);
    }
}

int main() {
    // Create a message and key
    message_t message = {
        "Hello, World!",
        "This is a secret key."
    };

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