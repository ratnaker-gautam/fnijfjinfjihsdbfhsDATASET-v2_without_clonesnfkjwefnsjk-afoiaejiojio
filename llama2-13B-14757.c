//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define MESSAGE_SIZE 32

typedef struct {
    char key[KEY_SIZE];
    char message[MESSAGE_SIZE];
} message_t;

void setup_key(message_t *message);
void encrypt(message_t *message);
void decrypt(message_t *message);

int main() {
    message_t message;
    setup_key(&message);
    encrypt(&message);
    decrypt(&message);
    return 0;
}

void setup_key(message_t *message) {
    char key[KEY_SIZE];
    printf("Enter your key (16 characters): ");
    fgets(key, KEY_SIZE, stdin);
    strtok(key, "\n");
    strcpy(message->key, key);
}

void encrypt(message_t *message) {
    char cipher[MESSAGE_SIZE];
    for (int i = 0; i < MESSAGE_SIZE; i++) {
        cipher[i] = message->message[i] ^ message->key[i % KEY_SIZE];
    }
    message->message[0] = cipher[0];
    message->message[MESSAGE_SIZE - 1] = cipher[MESSAGE_SIZE - 1];
}

void decrypt(message_t *message) {
    char plain[MESSAGE_SIZE];
    for (int i = 0; i < MESSAGE_SIZE; i++) {
        plain[i] = message->message[i] ^ message->key[i % KEY_SIZE];
    }
    message->message[0] = plain[0];
    message->message[MESSAGE_SIZE - 1] = plain[MESSAGE_SIZE - 1];
}