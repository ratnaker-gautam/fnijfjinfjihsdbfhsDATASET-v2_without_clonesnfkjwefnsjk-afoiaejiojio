//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <time.h>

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

    // Shuffle the key
    for (i = 0; i < KEY_SIZE; i++) {
        j = rand() % KEY_SIZE;
        temp = message->key[i];
        message->key[i] = message->key[j];
        message->key[j] = temp;
    }

    // Encrypt the message
    for (i = 0; i < MESSAGE_SIZE; i++) {
        j = message->message[i] + message->key[i % KEY_SIZE];
        j = (j << 1) ^ (j >> 1);
        j = (j << 1) ^ (j >> 1);
        message->message[i] = j;
    }
}

// Function to decrypt the message
void decrypt(message_t *message) {
    int i, j, k;
    char temp;

    // Shuffle the key
    for (i = 0; i < KEY_SIZE; i++) {
        j = rand() % KEY_SIZE;
        temp = message->key[i];
        message->key[i] = message->key[j];
        message->key[j] = temp;
    }

    // Decrypt the message
    for (i = 0; i < MESSAGE_SIZE; i++) {
        j = message->message[i] - message->key[i % KEY_SIZE];
        j = (j << 1) ^ (j >> 1);
        j = (j << 1) ^ (j >> 1);
        message->message[i] = j;
    }
}

int main() {
    message_t message;

    // Get the message from the user
    printf("Enter a message (max 256 characters): ");
    fgets(message.message, MESSAGE_SIZE, stdin);

    // Get the key from the user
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