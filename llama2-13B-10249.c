//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: intelligent
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_LENGTH 16
#define MESSAGE_LENGTH 256

// Define a struct to hold the message and its encryption
typedef struct {
    char message[MESSAGE_LENGTH];
    char key[KEY_LENGTH];
} message_t;

// Function to generate a random key
void generate_key(message_t *message) {
    int i;
    for (i = 0; i < KEY_LENGTH; i++) {
        message->key[i] = (char)rand() % 26 + 'a';
    }
}

// Function to encrypt the message
void encrypt(message_t *message) {
    int i, j, k;
    char c, d, e;
    char temp[MESSAGE_LENGTH];

    // Initialize the encryption variables
    for (i = 0; i < MESSAGE_LENGTH; i++) {
        temp[i] = message->message[i];
    }

    // Shift the message letters one position to the right
    for (i = 0; i < MESSAGE_LENGTH; i++) {
        temp[i] = temp[i + 1];
    }

    // XOR the message with the key
    for (i = 0; i < MESSAGE_LENGTH; i++) {
        c = message->key[i % KEY_LENGTH];
        for (j = 0; j < MESSAGE_LENGTH; j++) {
            d = temp[j];
            e = c ^ d;
            temp[j] = e;
        }
    }

    // Swap the first and last characters of the encrypted message
    temp[0] = temp[MESSAGE_LENGTH - 1];
    temp[MESSAGE_LENGTH - 1] = temp[0];

    // Replace the original message with the encrypted one
    for (i = 0; i < MESSAGE_LENGTH; i++) {
        message->message[i] = temp[i];
    }
}

// Function to decrypt the message
void decrypt(message_t *message) {
    int i, j, k;
    char c, d, e;
    char temp[MESSAGE_LENGTH];

    // Initialize the decryption variables
    for (i = 0; i < MESSAGE_LENGTH; i++) {
        temp[i] = message->message[i];
    }

    // Shift the message letters one position to the left
    for (i = 0; i < MESSAGE_LENGTH; i++) {
        temp[i] = temp[i - 1];
    }

    // XOR the message with the key (in reverse)
    for (i = 0; i < MESSAGE_LENGTH; i++) {
        c = message->key[i % KEY_LENGTH];
        for (j = 0; j < MESSAGE_LENGTH; j++) {
            d = temp[j];
            e = c ^ d;
            temp[j] = e;
        }
    }

    // Swap the first and last characters of the decrypted message
    temp[0] = temp[MESSAGE_LENGTH - 1];
    temp[MESSAGE_LENGTH - 1] = temp[0];

    // Replace the encrypted message with the decrypted one
    for (i = 0; i < MESSAGE_LENGTH; i++) {
        message->message[i] = temp[i];
    }
}

int main() {
    message_t message;
    generate_key(&message);
    encrypt(&message);
    decrypt(&message);
    printf("Original message: %s\n", message.message);
    printf("Encrypted message: %s\n", message.message);
    printf("Decrypted message: %s\n", message.message);
    return 0;
}