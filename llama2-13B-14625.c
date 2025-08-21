//LLAMA2-13B DATASET v1.0 Category: Modern Encryption ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGE_LENGTH 1024
#define MAX_KEY_LENGTH 32

// Define a struct to hold the message and key
typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
} message_t;

// Function to encrypt the message
void encrypt(message_t *message) {
    int i, j;
    char c, d, e, f;

    // Iterate through each character in the message
    for (i = 0; i < strlen(message->message); i++) {
        // Get the current character and its index
        c = message->message[i];
        j = i + 1;

        // Shift the character to the right by one position
        message->message[j] = message->message[i];

        // Calculate the new character based on the key
        d = message->key[0];
        e = message->key[1];
        f = message->key[2];

        // Apply the Caesar cipher
        c = (c + d) % 26;
        c = (c + e) % 26;
        c = (c + f) % 26;

        // Store the new character in the message
        message->message[i] = c;
    }
}

// Function to decrypt the message
void decrypt(message_t *message) {
    int i, j;
    char c, d, e, f;

    // Iterate through each character in the message
    for (i = 0; i < strlen(message->message); i++) {
        // Get the current character and its index
        c = message->message[i];
        j = i + 1;

        // Shift the character to the right by one position
        message->message[j] = message->message[i];

        // Calculate the new character based on the key
        d = message->key[0];
        e = message->key[1];
        f = message->key[2];

        // Apply the Caesar cipher
        c = (c - d) % 26;
        c = (c - e) % 26;
        c = (c - f) % 26;

        // Store the new character in the message
        message->message[i] = c;
    }
}

int main() {
    message_t message;
    char encrypted_message[MAX_MESSAGE_LENGTH];

    // Get the message from the user
    printf("Enter a message (max %d characters): ", MAX_MESSAGE_LENGTH);
    fgets(message.message, MAX_MESSAGE_LENGTH, stdin);

    // Get the key from the user
    printf("Enter a key (max %d characters): ", MAX_KEY_LENGTH);
    fgets(message.key, MAX_KEY_LENGTH, stdin);

    // Encrypt the message
    encrypt(&message);

    // Print the encrypted message
    printf("Encrypted message: ");
    for (int i = 0; i < strlen(message.message); i++) {
        printf("%c", message.message[i]);
    }
    printf("\n");

    // Decrypt the message
    decrypt(&message);

    // Print the decrypted message
    printf("Decrypted message: ");
    for (int i = 0; i < strlen(message.message); i++) {
        printf("%c", message.message[i]);
    }
    printf("\n");

    return 0;
}