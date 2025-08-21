//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define MESSAGE_SIZE 256

typedef struct {
    char key[KEY_SIZE];
    char message[MESSAGE_SIZE];
} message_t;

void init_key(message_t *message);
void encrypt(message_t *message);
void decrypt(message_t *message);

int main() {
    message_t message;

    // Generate a random key
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        message.key[i] = (char)rand() % 256;
    }

    // Set the message
    strcpy(message.message, "Hello, world!");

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

void init_key(message_t *message) {
    // Initialize the key with a random value
    for (int i = 0; i < KEY_SIZE; i++) {
        message->key[i] = (char)rand() % 256;
    }
}

void encrypt(message_t *message) {
    // Loop through each character of the message
    for (int i = 0; i < MESSAGE_SIZE; i++) {
        // XOR the character with the corresponding key value
        message->message[i] = message->message[i] ^ message->key[i];
    }
}

void decrypt(message_t *message) {
    // Loop through each character of the message
    for (int i = 0; i < MESSAGE_SIZE; i++) {
        // XOR the character with the corresponding key value (in reverse)
        message->message[i] = message->message[i] ^ message->key[MESSAGE_SIZE - i - 1];
    }
}