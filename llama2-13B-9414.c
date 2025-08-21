//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 50
#define KEY_LENGTH 10

// Define a struct to hold the encrypted message
typedef struct {
    char message[MAX_LENGTH];
    char key[KEY_LENGTH];
} message_t;

// Define a function to encrypt the message
void encrypt(message_t *message) {
    int i, j;
    char c, d;
    char key[KEY_LENGTH];

    // Generate a random key
    for (i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'A';
    }

    // Encrypt the message
    for (i = 0; i < strlen(message->message); i++) {
        c = message->message[i];
        d = (c + key[i%KEY_LENGTH]) % 26;
        message->message[i] = d + 'A';
    }
}

// Define a function to decrypt the message
void decrypt(message_t *message) {
    int i, j;
    char c, d;
    char key[KEY_LENGTH];

    // Generate a random key
    for (i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'A';
    }

    // Decrypt the message
    for (i = 0; i < strlen(message->message); i++) {
        c = message->message[i];
        d = (c - key[i%KEY_LENGTH]) % 26;
        message->message[i] = d + 'A';
    }
}

int main() {
    message_t message;

    // Prompt the user for the message
    printf("Enter a message: ");
    fgets(message.message, MAX_LENGTH, stdin);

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