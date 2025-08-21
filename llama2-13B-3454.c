//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define MESSAGE_SIZE 64

// Define a struct to hold the message and key
typedef struct {
    char message[MESSAGE_SIZE];
    char key[KEY_SIZE];
} message_t;

// Function to initialize the message and key with random data
void init_message_key(message_t *message, char *key) {
    int i;
    for (i = 0; i < MESSAGE_SIZE; i++) {
        message->message[i] = (char)rand() % 26 + 'a';
    }
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = (char)rand() % 26 + 'a';
    }
}

// Function to encrypt the message using the Caesar Cipher
void encrypt_message(message_t *message, char *key) {
    int i;
    for (i = 0; i < MESSAGE_SIZE; i++) {
        message->message[i] = (char)(message->message[i] + (key[i % KEY_SIZE] - 'a') * 3);
    }
}

// Function to decrypt the message using the Caesar Cipher
void decrypt_message(message_t *message, char *key) {
    int i;
    for (i = 0; i < MESSAGE_SIZE; i++) {
        message->message[i] = (char)(message->message[i] - (key[i % KEY_SIZE] - 'a') * 3);
    }
}

int main() {
    message_t message;
    char key[KEY_SIZE];

    // Initialize the message and key with random data
    init_message_key(&message, key);

    // Encrypt the message
    encrypt_message(&message, key);

    // Print the encrypted message
    printf("Encrypted message: %s\n", message.message);

    // Decrypt the message
    decrypt_message(&message, key);

    // Print the decrypted message
    printf("Decrypted message: %s\n", message.message);

    return 0;
}