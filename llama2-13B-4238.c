//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MESSAGE_LENGTH 50
#define MAX_KEY_LENGTH 20

// Define a struct to hold the message and key
typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
} message_t;

// Function to encrypt the message
void encrypt(message_t *message) {
    int i, j;
    char encrypted_char;

    // Iterate through each character of the message
    for (i = 0; i < strlen(message->message); i++) {
        // Get the current character and its ascii value
        char curr_char = message->message[i];
        int curr_ascii = curr_char;

        // Shift the ascii value based on the key
        for (j = 0; j < strlen(message->key); j++) {
            int key_char = message->key[j];
            curr_ascii = (curr_ascii + key_char) % 255;
        }

        // Convert the ascii value to a character
        encrypted_char = curr_ascii;

        // Print the encrypted character
        printf("%c", encrypted_char);
    }
}

// Function to decrypt the message
void decrypt(message_t *message) {
    int i, j;
    char decrypted_char;

    // Iterate through each character of the message
    for (i = 0; i < strlen(message->message); i++) {
        // Get the current character and its ascii value
        char curr_char = message->message[i];
        int curr_ascii = curr_char;

        // Shift the ascii value based on the key
        for (j = 0; j < strlen(message->key); j++) {
            int key_char = message->key[j];
            curr_ascii = (curr_ascii - key_char) % 255;
        }

        // Convert the ascii value to a character
        decrypted_char = curr_ascii;

        // Print the decrypted character
        printf("%c", decrypted_char);
    }
}

int main() {
    message_t message = {
        "The quick brown fox jumps over the lazy dog.",
        "key"
    };

    encrypt(&message);
    decrypt(&message);

    return 0;
}