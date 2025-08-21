//Falcon-180B DATASET v1.0 Category: Encryption ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_KEY_LENGTH 64
#define MAX_MESSAGE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    char encrypted_message[MAX_MESSAGE_LENGTH];
} message_t;

void generate_random_key(char* key) {
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = (char) (rand() % 26 + 'A');
    }
    key[MAX_KEY_LENGTH - 1] = '\0';
}

int is_valid_key(char* key) {
    for (int i = 0; i < strlen(key); i++) {
        if (!isalpha(key[i])) {
            return 0;
        }
    }
    return 1;
}

void encrypt_message(message_t* message) {
    int key_index = 0;
    for (int i = 0; i < strlen(message->message); i++) {
        if (isalpha(message->message[i])) {
            if (isupper(message->message[i])) {
                message->encrypted_message[i] = (char) (message->message[i] + (int) message->key[key_index] - 65);
            } else {
                message->encrypted_message[i] = (char) (message->message[i] + (int) message->key[key_index] - 97);
            }
        } else {
            message->encrypted_message[i] = message->message[i];
        }
        key_index = (key_index + 1) % strlen(message->key);
    }
    message->encrypted_message[strlen(message->message)] = '\0';
}

void decrypt_message(message_t* message) {
    int key_index = 0;
    for (int i = 0; i < strlen(message->encrypted_message); i++) {
        if (isalpha(message->encrypted_message[i])) {
            if (isupper(message->encrypted_message[i])) {
                message->message[i] = (char) ((int) message->encrypted_message[i] - (int) message->key[key_index] + 65);
            } else {
                message->message[i] = (char) ((int) message->encrypted_message[i] - (int) message->key[key_index] + 97);
            }
        } else {
            message->message[i] = message->encrypted_message[i];
        }
        key_index = (key_index + 1) % strlen(message->key);
    }
    message->message[strlen(message->encrypted_message)] = '\0';
}

int main() {
    message_t message;
    generate_random_key(message.key);
    while (!is_valid_key(message.key)) {
        generate_random_key(message.key);
    }
    printf("Enter a message to encrypt: ");
    scanf("%s", message.message);
    encrypt_message(&message);
    printf("Encrypted message: %s\n", message.encrypted_message);
    printf("Enter the encrypted message to decrypt: ");
    scanf("%s", message.encrypted_message);
    decrypt_message(&message);
    printf("Decrypted message: %s\n", message.message);
    return 0;
}