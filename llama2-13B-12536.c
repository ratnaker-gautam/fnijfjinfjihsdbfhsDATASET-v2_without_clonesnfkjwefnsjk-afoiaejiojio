//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_LENGTH 16
#define MAX_MESSAGE_LENGTH 1024

// Define a struct to hold the message and its encryption
typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    char key[KEY_LENGTH];
} message_t;

// Function to encrypt the message
void encrypt(message_t *message) {
    int i, j, k;
    char c, d, e;

    // Generate a random key if one is not provided
    if (message->key[0] == '\0') {
        for (i = 0; i < KEY_LENGTH; i++) {
            message->key[i] = (rand() % 26) + 'A';
        }
    }

    // Encrypt the message
    for (i = 0; i < strlen(message->message); i++) {
        c = message->message[i];
        d = (c >= 'A' && c <= 'Z') ? (c - 'A' + 'a') : c;
        e = d + (rand() % 26);
        message->message[i] = e;
    }
}

// Function to decrypt the message
void decrypt(message_t *message) {
    int i, j, k;
    char c, d, e;

    // Decrypt the message
    for (i = 0; i < strlen(message->message); i++) {
        c = message->message[i];
        d = (c >= 'A' && c <= 'Z') ? (c - 'A' + 'a') : c;
        e = d - (rand() % 26);
        message->message[i] = e;
    }
}

int main() {
    message_t message;
    char encrypted_message[MAX_MESSAGE_LENGTH];

    // Prompt the user for the message and key
    printf("Enter a message (max %d characters): ", MAX_MESSAGE_LENGTH);
    fgets(message.message, MAX_MESSAGE_LENGTH, stdin);
    printf("Enter a key (max %d characters): ", KEY_LENGTH);
    fgets(message.key, KEY_LENGTH, stdin);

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