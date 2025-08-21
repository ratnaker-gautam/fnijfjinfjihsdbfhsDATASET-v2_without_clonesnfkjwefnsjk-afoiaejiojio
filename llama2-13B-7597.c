//LLAMA2-13B DATASET v1.0 Category: Modern Encryption ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define KEY_SIZE 16
#define MESSAGE_SIZE 256

// Define a struct to hold the message and its encryption
typedef struct {
    char message[MESSAGE_SIZE];
    char key[KEY_SIZE];
} message_t;

// Function to encrypt the message
void encrypt(message_t *message) {
    int i, j, k;
    char temp;

    // Generate a random key if one is not provided
    if (strlen(message->key) == 0) {
        for (i = 0; i < KEY_SIZE; i++) {
            message->key[i] = rand() % 26 + 'A';
        }
    }

    // Loop through each character of the message
    for (i = 0; i < MESSAGE_SIZE; i++) {
        temp = message->message[i];

        // XOR the message character with the corresponding key character
        for (j = 0; j < KEY_SIZE; j++) {
            temp = temp ^ message->key[j];
        }

        // Encrypt the character
        message->message[i] = temp;
    }
}

// Function to decrypt the message
void decrypt(message_t *message) {
    int i, j, k;
    char temp;

    // Loop through each character of the message
    for (i = 0; i < MESSAGE_SIZE; i++) {
        temp = message->message[i];

        // XOR the message character with the corresponding key character
        for (j = 0; j < KEY_SIZE; j++) {
            temp = temp ^ message->key[j];
        }

        // Decrypt the character
        message->message[i] = temp;
    }
}

int main() {
    message_t message;

    // Prompt the user for the message and key
    printf("Enter a message (max 256 characters): ");
    fgets(message.message, MESSAGE_SIZE, stdin);
    printf("Enter a key (max 16 characters): ");
    fgets(message.key, KEY_SIZE, stdin);

    // Encrypt the message
    encrypt(&message);

    // Print the encrypted message
    printf("Encrypted message: ");
    for (int i = 0; i < MESSAGE_SIZE; i++) {
        printf("%c", message.message[i]);
    }
    printf("\n");

    // Decrypt the message
    decrypt(&message);

    // Print the decrypted message
    printf("Decrypted message: ");
    for (int i = 0; i < MESSAGE_SIZE; i++) {
        printf("%c", message.message[i]);
    }
    printf("\n");

    return 0;
}