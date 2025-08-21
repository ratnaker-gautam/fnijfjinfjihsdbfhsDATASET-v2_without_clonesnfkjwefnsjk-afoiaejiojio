//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: careful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define MESSAGE_SIZE 256

// Define a struct to hold the message and the key
typedef struct {
    char message[MESSAGE_SIZE];
    char key[KEY_SIZE];
} message_t;

// Function to encrypt the message
void encrypt(message_t *message) {
    int i, j, k;
    char temp;

    // Shift the message by a certain number of positions based on the key
    for (i = 0; i < KEY_SIZE; i++) {
        for (j = 0; j < MESSAGE_SIZE; j++) {
            k = (j + message->key[i] - 'A') % MESSAGE_SIZE;
            temp = message->message[j];
            message->message[j] = message->message[k];
            message->message[k] = temp;
        }
    }
}

// Function to decrypt the message
void decrypt(message_t *message) {
    int i, j, k;
    char temp;

    // Shift the message by a certain number of positions based on the key in reverse
    for (i = 0; i < KEY_SIZE; i++) {
        for (j = 0; j < MESSAGE_SIZE; j++) {
            k = (j + message->key[i] - 'A') % MESSAGE_SIZE;
            temp = message->message[j];
            message->message[j] = message->message[k];
            message->message[k] = temp;
        }
    }
}

int main() {
    message_t message = {
        "Hello, World!",
        "abcdefghijklmnopqrstuvwxyz"
    };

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