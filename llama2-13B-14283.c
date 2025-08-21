//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: curious
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MESSAGE_LENGTH 100
#define MAX_KEY_LENGTH 20

// Structure to hold the message and key
typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
} message_t;

// Function to encrypt the message
void encrypt(message_t *message) {
    int i, j;
    char c;
    char encrypted[MAX_MESSAGE_LENGTH];

    // Shuffle the message
    for (i = 0; i < strlen(message->message); i++) {
        c = message->message[i];
        j = (rand() % strlen(message->message)) + 1;
        message->message[i] = message->message[j];
        message->message[j] = c;
    }

    // Encrypt the message using the Caesar Cipher
    for (i = 0; i < strlen(message->message); i++) {
        c = message->message[i];
        if (c >= 'a' && c <= 'z') {
            c = (c + 3) % 26;
        } else if (c >= 'A' && c <= 'Z') {
            c = (c + 3) % 26;
        } else {
            c = c;
        }
        message->message[i] = c;
    }

    // Print the encrypted message
    printf("Encrypted message: ");
    for (i = 0; i < strlen(message->message); i++) {
        printf("%c", message->message[i]);
    }
    printf("\n");
}

// Function to decrypt the message
void decrypt(message_t *message) {
    int i, j;
    char c;
    char decrypted[MAX_MESSAGE_LENGTH];

    // Shuffle the message
    for (i = 0; i < strlen(message->message); i++) {
        c = message->message[i];
        j = (rand() % strlen(message->message)) + 1;
        message->message[i] = message->message[j];
        message->message[j] = c;
    }

    // Decrypt the message using the Caesar Cipher
    for (i = 0; i < strlen(message->message); i++) {
        c = message->message[i];
        if (c >= 'a' && c <= 'z') {
            c = (c - 3) % 26;
        } else if (c >= 'A' && c <= 'Z') {
            c = (c - 3) % 26;
        } else {
            c = c;
        }
        decrypted[i] = c;
    }

    // Print the decrypted message
    printf("Decrypted message: ");
    for (i = 0; i < strlen(decrypted); i++) {
        printf("%c", decrypted[i]);
    }
    printf("\n");
}

int main() {
    message_t message = {
        "This is a secret message!",
        "secretkey"
    };

    encrypt(&message);
    decrypt(&message);

    return 0;
}