//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: careful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define MAX_MESSAGE_LENGTH 256

// Structure to hold the message and its encryption
typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    char key[KEY_SIZE];
} message_t;

// Function to encrypt a message
void encrypt(message_t *message) {
    int i, j, k;
    char temp;

    // Generate a random key
    srand(time(NULL));
    for (i = 0; i < KEY_SIZE; i++) {
        message->key[i] = rand() % 256;
    }

    // Encrypt the message
    for (i = 0; i < strlen(message->message); i++) {
        temp = message->message[i];
        j = (temp >= 'A' && temp <= 'Z') ? (temp - 'A' + 'a') : (temp - '0');
        k = (j + message->key[i % KEY_SIZE]) % 256;
        message->message[i] = (char)k;
    }
}

// Function to decrypt an encrypted message
void decrypt(message_t *message) {
    int i, j, k;
    char temp;

    // Generate the inverse of the key
    for (i = 0; i < KEY_SIZE; i++) {
        message->key[i] = (char)((i % 256) % 256);
    }

    // Decrypt the message
    for (i = 0; i < strlen(message->message); i++) {
        temp = message->message[i];
        j = (temp >= 'A' && temp <= 'Z') ? (temp - 'A' + 'a') : (temp - '0');
        k = (j + message->key[i % KEY_SIZE]) % 256;
        message->message[i] = (char)k;
    }
}

int main() {
    message_t message = {"Hello, World!"};
    encrypt(&message);
    printf("%s\n", message.message);
    decrypt(&message);
    printf("%s\n", message.message);
    return 0;
}