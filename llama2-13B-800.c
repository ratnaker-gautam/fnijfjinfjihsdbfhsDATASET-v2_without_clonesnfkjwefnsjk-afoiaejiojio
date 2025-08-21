//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MESSAGE_LENGTH 1024
#define MAX_KEY_LENGTH 256

// Structure to hold the message and key
typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
} message_key_t;

// Function to encrypt the message
void encrypt_message(message_key_t *message, char *key) {
    int i, j;
    char temp;

    // Loop through the message and key
    for (i = 0; i < strlen(message->message); i++) {
        // XOR the message character with the corresponding key character
        temp = message->message[i] ^ key[i % strlen(key)];

        // If the resulting character is less than 0, add 26 to make it positive
        if (temp < 0) {
            temp += 26;
        }

        // Store the encrypted character in the message
        message->message[i] = temp;
    }
}

// Function to decrypt the message
void decrypt_message(message_key_t *message, char *key) {
    int i, j;
    char temp;

    // Loop through the message and key
    for (i = 0; i < strlen(message->message); i++) {
        // XOR the message character with the corresponding key character
        temp = message->message[i] ^ key[i % strlen(key)];

        // If the resulting character is greater than 25, subtract 26 to make it negative
        if (temp > 25) {
            temp -= 26;
        }

        // Store the decrypted character in the message
        message->message[i] = temp;
    }
}

int main() {
    message_key_t message;
    char key[] = "This is a secret key";

    // Get the message from the user
    printf("Enter a message: ");
    fgets(message.message, MAX_MESSAGE_LENGTH, stdin);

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