//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: detailed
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
} message_t;

// Function to generate a random key
void generate_key(message_t *message) {
    int i;
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        message->key[i] = (char)rand() % 26 + 'a';
    }
}

// Function to encrypt the message
void encrypt(message_t *message) {
    int i, j;
    char c, d;
    for (i = 0; i < strlen(message->message); i++) {
        c = message->message[i];
        for (j = 0; j < strlen(message->key); j++) {
            d = message->key[j];
            c = (c + d) % 26;
            if (c > 'z') {
                c = c - 'z';
            }
            message->message[i] = c;
        }
    }
}

// Function to decrypt the message
void decrypt(message_t *message) {
    int i, j;
    char c, d;
    for (i = 0; i < strlen(message->message); i++) {
        c = message->message[i];
        for (j = 0; j < strlen(message->key); j++) {
            d = message->key[j];
            c = (c - d + 26) % 26;
            if (c < 'a') {
                c = c + 'z';
            }
            message->message[i] = c;
        }
    }
}

int main() {
    message_t message;
    generate_key(&message);
    encrypt(&message);
    printf("Encrypted message: %s\n", message.message);
    decrypt(&message);
    printf("Decrypted message: %s\n", message.message);
    return 0;
}