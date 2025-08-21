//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define MESSAGE_SIZE 256

// Define a struct to hold the message and key
struct message {
    char message[MESSAGE_SIZE];
    char key[KEY_SIZE];
};

// Define a function to encrypt the message
void encrypt(struct message *message) {
    // Generate a random key
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        message->key[i] = rand() % 26 + 'a';
    }

    // Define a Caesar cipher function
    void caesar_cipher(char *message, int shift) {
        for (int i = 0; i < MESSAGE_SIZE; i++) {
            message[i] = (message[i] + shift) % 26;
        }
    }

    // Encrypt the message using the Caesar cipher
    caesar_cipher(message->message, message->key[0] - 'a');
}

// Define a function to decrypt the message
void decrypt(struct message *message) {
    // Define a Caesar cipher function
    void caesar_cipher(char *message, int shift) {
        for (int i = 0; i < MESSAGE_SIZE; i++) {
            message[i] = (message[i] + shift) % 26;
        }
    }

    // Decrypt the message using the Caesar cipher
    caesar_cipher(message->message, message->key[0] - 'a');
}

int main() {
    // Create a message and key
    struct message message = {
        .message = "Hello, world!",
        .key = "abcdefghijklmnopqrstuvwxyz"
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