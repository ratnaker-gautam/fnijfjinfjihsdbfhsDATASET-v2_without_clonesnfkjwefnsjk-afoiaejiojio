//Falcon-180B DATASET v1.0 Category: Encryption ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_KEY_LENGTH 32
#define MAX_MESSAGE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
} message_t;

void read_message(message_t *message) {
    printf("Enter the message to be encrypted: ");
    fgets(message->message, MAX_MESSAGE_LENGTH, stdin);
}

void read_key(message_t *message) {
    printf("Enter the encryption key: ");
    fgets(message->key, MAX_KEY_LENGTH, stdin);
}

void generate_key(message_t *message) {
    char key[MAX_KEY_LENGTH];
    srand(time(NULL));
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'A';
    }
    strcpy(message->key, key);
}

void encrypt_message(message_t *message) {
    int message_length = strlen(message->message);
    for (int i = 0; i < message_length; i++) {
        char c = tolower(message->message[i]);
        if (isalpha(c)) {
            int key_index = tolower(message->key[i % MAX_KEY_LENGTH]) - 'a';
            message->message[i] = 'a' + ((c - 'a' + key_index) % 26);
        }
    }
}

void decrypt_message(message_t *message) {
    int message_length = strlen(message->message);
    for (int i = 0; i < message_length; i++) {
        char c = tolower(message->message[i]);
        if (isalpha(c)) {
            int key_index = tolower(message->key[i % MAX_KEY_LENGTH]) - 'a';
            message->message[i] = 'a' + ((c - 'a' - key_index + 26) % 26);
        }
    }
}

void print_message(message_t *message) {
    printf("Encrypted message: %s\n", message->message);
}

void print_key(message_t *message) {
    printf("Encryption key: %s\n", message->key);
}

int main() {
    message_t message;
    read_message(&message);
    read_key(&message);
    generate_key(&message);
    encrypt_message(&message);
    print_message(&message);
    decrypt_message(&message);
    print_key(&message);
    return 0;
}