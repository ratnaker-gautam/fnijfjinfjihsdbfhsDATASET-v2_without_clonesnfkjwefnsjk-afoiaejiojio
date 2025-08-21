//Falcon-180B DATASET v1.0 Category: Encryption ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    char encrypted_message[MAX_MESSAGE_LENGTH];
} message_t;

void generate_key(message_t* message) {
    int i;
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        message->key[i] = rand() % 26 + 'a';
    }
}

void encrypt_message(message_t* message) {
    int i, j, key_index;
    for (i = 0, key_index = 0; i < strlen(message->message); i++) {
        if (isalpha(message->message[i])) {
            message->encrypted_message[i] = message->key[key_index] ^ toupper(message->message[i]);
            key_index++;
            if (key_index == MAX_KEY_LENGTH) {
                key_index = 0;
            }
        } else {
            message->encrypted_message[i] = message->message[i];
        }
    }
}

void decrypt_message(message_t* message) {
    int i, j, key_index;
    for (i = 0, key_index = 0; i < strlen(message->encrypted_message); i++) {
        if (isalpha(message->encrypted_message[i])) {
            message->message[i] = 'a' + (message->encrypted_message[i] - message->key[key_index] + 26) % 26;
            key_index++;
            if (key_index == MAX_KEY_LENGTH) {
                key_index = 0;
            }
        } else {
            message->message[i] = message->encrypted_message[i];
        }
    }
}

int main() {
    message_t message;
    generate_key(&message);
    printf("Enter a message to encrypt: ");
    fgets(message.message, MAX_MESSAGE_LENGTH, stdin);
    encrypt_message(&message);
    printf("Encrypted message: %s\n", message.encrypted_message);
    decrypt_message(&message);
    printf("Decrypted message: %s\n", message.message);
    return 0;
}