//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_MESSAGE_LENGTH 1024
#define MAX_KEY_LENGTH 256

// Define a struct to hold the message and key
typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
} message_t;

// Function to encrypt the message
void encrypt(message_t *message) {
    int i, j, k;
    char c;

    // Generate a random key if one is not provided
    if (message->key[0] == '\0') {
        srand(time(NULL));
        for (i = 0; i < MAX_KEY_LENGTH; i++) {
            message->key[i] = rand() % 26 + 'A';
        }
    }

    // Encrypt the message
    for (i = 0; i < strlen(message->message); i++) {
        c = message->message[i];
        j = (c >= 'A' && c <= 'Z') ? (c - 'A' + 'a') : (c + 'A' - 'a');
        k = (j >= '0' && j <= '9') ? (j - '0' + 'A') : (j + '0' - 'A');
        message->message[i] = k;
    }
}

// Function to decrypt the message
void decrypt(message_t *message) {
    int i, j, k;
    char c;

    // Decrypt the message
    for (i = 0; i < strlen(message->message); i++) {
        c = message->message[i];
        j = (c >= 'A' && c <= 'Z') ? (c - 'A' + 'a') : (c + 'A' - 'a');
        k = (j >= '0' && j <= '9') ? (j - '0' + 'a') : (j + '0' - 'a');
        message->message[i] = c;
    }
}

int main() {
    message_t message;

    // Get the message and key from the user
    printf("Enter a message (up to 1024 characters): ");
    fgets(message.message, MAX_MESSAGE_LENGTH, stdin);
    printf("Enter a key (up to 256 characters): ");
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