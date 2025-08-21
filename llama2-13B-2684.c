//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define MAX_MESSAGE_LENGTH 1024

// Define a struct to hold the message and its encryption
typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    char key[KEY_SIZE];
} message_t;

// Function to generate a random key
void generate_key(message_t *msg) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        msg->key[i] = rand() % 26 + 'a';
    }
}

// Function to encrypt the message
void encrypt(message_t *msg) {
    int i, j;
    char temp;
    for (i = 0; i < strlen(msg->message); i++) {
        // XOR the message with the key
        temp = msg->message[i] ^ msg->key[i % KEY_SIZE];
        // XOR again with a random value
        temp ^= rand() % 26 + 'a';
        // Store the encrypted character in the message
        msg->message[i] = temp;
    }
}

// Function to decrypt the message
void decrypt(message_t *msg) {
    int i, j;
    char temp;
    for (i = 0; i < strlen(msg->message); i++) {
        // XOR the message with the key (backwards)
        temp = msg->message[i] ^ msg->key[KEY_SIZE - 1 - (i % KEY_SIZE)];
        // XOR again with a random value (backwards)
        temp ^= rand() % 26 + 'a';
        // Store the decrypted character in the message
        msg->message[i] = temp;
    }
}

int main() {
    message_t message = {
        "Hello, World!",
        {'e', 'x', 'a', 'm', 'p', 'l', 'e', ' '}
    };

    generate_key(&message);
    encrypt(&message);
    printf("Encrypted message: %s\n", message.message);

    decrypt(&message);
    printf("Decrypted message: %s\n", message.message);

    return 0;
}