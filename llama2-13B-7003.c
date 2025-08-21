//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define PASSPHRASE "Peaceful Garden"

// Structure to hold the encrypted message and the key
typedef struct {
    char message[100];
    char key[100];
} message_t;

// Function to encrypt the message
void encrypt(message_t *message) {
    // Generate a random key
    srand(time(NULL));
    char key[100];
    for (int i = 0; i < 100; i++) {
        key[i] = 'a' + (rand() % 26);
    }

    // Encrypt the message
    for (int i = 0; i < strlen(message->message); i++) {
        message->message[i] = (message->message[i] + key[i % strlen(key)]) % 26;
    }
}

// Function to decrypt the message
void decrypt(message_t *message) {
    // Generate the inverse key
    char inv_key[100];
    for (int i = 0; i < 100; i++) {
        inv_key[i] = 'a' - (rand() % 26);
    }

    // Decrypt the message
    for (int i = 0; i < strlen(message->message); i++) {
        message->message[i] = (message->message[i] - inv_key[i % strlen(inv_key)]) % 26;
    }
}

int main() {
    message_t message;
    printf("Enter a message: ");
    fgets(message.message, 100, stdin);
    encrypt(&message);
    printf("Encrypted message: %s\n", message.message);
    decrypt(&message);
    printf("Decrypted message: %s\n", message.message);
    return 0;
}