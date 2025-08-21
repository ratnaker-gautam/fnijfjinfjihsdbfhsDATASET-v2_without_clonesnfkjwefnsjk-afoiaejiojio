//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 16
#define MAX_MESSAGE_LENGTH 1024

typedef struct {
    char key[KEY_SIZE];
    char message[MAX_MESSAGE_LENGTH];
} message_t;

void generate_key(message_t *message);
void encrypt(message_t *message);
void decrypt(message_t *message);

int main() {
    message_t message;
    generate_key(&message);
    encrypt(&message);
    decrypt(&message);
    return 0;
}

void generate_key(message_t *message) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        message->key[i] = (char)('a' + (rand() % 26));
    }
}

void encrypt(message_t *message) {
    int i, j;
    for (i = 0; i < strlen(message->message); i++) {
        for (j = 0; j < KEY_SIZE; j++) {
            message->message[i] = (char)((message->message[i] + message->key[j]) % 26);
        }
    }
}

void decrypt(message_t *message) {
    int i, j;
    for (i = 0; i < strlen(message->message); i++) {
        for (j = 0; j < KEY_SIZE; j++) {
            message->message[i] = (char)((message->message[i] - message->key[j]) % 26);
        }
    }
}