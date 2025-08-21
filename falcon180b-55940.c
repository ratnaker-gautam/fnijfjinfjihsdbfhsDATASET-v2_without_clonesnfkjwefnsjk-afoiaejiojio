//Falcon-180B DATASET v1.0 Category: Encryption ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
} Message;

void generate_key(char* key) {
    srand(time(NULL));
    for (int i = 0; i < strlen(key); i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[strlen(key)] = '\0';
}

void encrypt_message(Message* message) {
    int key_length = strlen(message->key);
    int message_length = strlen(message->message);

    for (int i = 0; i < message_length; i++) {
        if (isalpha(message->message[i])) {
            message->message[i] = (message->message[i] - 'a' + key_length) % 26 + 'a';
        }
    }
}

void decrypt_message(Message* message) {
    int key_length = strlen(message->key);

    for (int i = 0; i < strlen(message->message); i++) {
        if (isalpha(message->message[i])) {
            message->message[i] = (message->message[i] - 'a' - key_length + 26) % 26 + 'a';
        }
    }
}

int main() {
    Message message;
    char key[MAX_KEY_LENGTH];
    char message_text[MAX_MESSAGE_LENGTH];

    printf("Enter a message to encrypt: ");
    fgets(message_text, MAX_MESSAGE_LENGTH, stdin);
    strcpy(message.message, message_text);

    printf("Enter a key (leave blank for a randomly generated key): ");
    fgets(key, MAX_KEY_LENGTH, stdin);

    if (strlen(key) == 0) {
        generate_key(key);
        printf("Generated key: %s\n", key);
    }

    strcpy(message.key, key);
    encrypt_message(&message);
    printf("Encrypted message: %s\n", message.message);

    decrypt_message(&message);
    printf("Decrypted message: %s\n", message.message);

    return 0;
}