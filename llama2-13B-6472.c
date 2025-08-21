//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: happy
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MESSAGE_LENGTH 100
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

    // Create a random key
    srand(time(NULL));
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        message->key[i] = 'a' + (rand() % 26);
    }

    // Encrypt the message
    for (i = 0; i < MAX_MESSAGE_LENGTH; i++) {
        c = message->message[i];
        d = c ^ message->key[i % MAX_KEY_LENGTH];
        message->message[i] = d;
    }
}

// Function to decrypt the message
void decrypt(message_t *message) {
    int i, j, k;
    char c, d;

    // Create a random key
    srand(time(NULL));
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        message->key[i] = 'a' + (rand() % 26);
    }

    // Decrypt the message
    for (i = 0; i < MAX_MESSAGE_LENGTH; i++) {
        c = message->message[i];
        d = c ^ message->key[i % MAX_KEY_LENGTH];
        message->message[i] = d;
    }
}

int main() {
    message_t message = {"Hello, World!"};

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