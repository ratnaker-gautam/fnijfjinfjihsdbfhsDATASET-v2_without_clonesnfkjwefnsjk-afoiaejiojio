//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_MESSAGE_LENGTH 1024
#define MAX_KEY_LENGTH 32

// Define a struct to hold the message and key
struct message {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
};

// Function to encrypt the message
void encrypt(struct message *message) {
    int i, j, k;
    char c, d, e, f;

    // Initialize the encryption key
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        message->key[i] = 'a';
    }

    // Iterate through the message
    for (i = 0; i < strlen(message->message); i++) {
        c = message->message[i];

        // Calculate the substitution cipher
        for (j = 0; j < MAX_KEY_LENGTH; j++) {
            d = message->key[j];
            e = (d == 'a') ? 'e' : (d == 'e' ? 'a' : d);
            f = (e == 'a') ? 'e' : (e == 'e' ? 'a' : e);
            c = (c == 'a') ? 'e' : (c == 'e' ? 'a' : c);
        }

        // Encrypt the character
        message->message[i] = c;
    }
}

// Function to decrypt the message
void decrypt(struct message *message) {
    int i, j, k;
    char c, d, e, f;

    // Initialize the encryption key
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        message->key[i] = 'a';
    }

    // Iterate through the message
    for (i = 0; i < strlen(message->message); i++) {
        c = message->message[i];

        // Calculate the substitution cipher
        for (j = 0; j < MAX_KEY_LENGTH; j++) {
            d = message->key[j];
            e = (d == 'a') ? 'e' : (d == 'e' ? 'a' : d);
            f = (e == 'a') ? 'e' : (e == 'e' ? 'a' : e);
            c = (c == 'a') ? 'e' : (c == 'e' ? 'a' : c);
        }

        // Decrypt the character
        message->message[i] = c;
    }
}

int main() {
    struct message message;

    // Prompt the user for the message and key
    printf("Enter a message: ");
    fgets(message.message, MAX_MESSAGE_LENGTH, stdin);
    printf("Enter a key: ");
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