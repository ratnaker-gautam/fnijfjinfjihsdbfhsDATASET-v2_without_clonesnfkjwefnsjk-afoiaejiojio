//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: modular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 16
#define MESSAGE_SIZE 32

typedef struct {
    char key[KEY_SIZE];
    char message[MESSAGE_SIZE];
} message_t;

void init_key(message_t *msg);
void encrypt(message_t *msg);
void decrypt(message_t *msg);

int main() {
    message_t message;
    init_key(&message);
    printf("Original message: %s\n", message.message);
    encrypt(&message);
    printf("Encrypted message: %s\n", message.message);
    decrypt(&message);
    printf("Decrypted message: %s\n", message.message);
    return 0;
}

void init_key(message_t *msg) {
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        msg->key[i] = (char)rand() % 26 + 'A';
    }
}

void encrypt(message_t *msg) {
    for (int i = 0; i < MESSAGE_SIZE; i += BLOCK_SIZE) {
        char block[BLOCK_SIZE];
        for (int j = 0; j < BLOCK_SIZE; j++) {
            block[j] = msg->message[i + j];
        }
        for (int j = 0; j < BLOCK_SIZE; j++) {
            block[j] = block[j] + msg->key[i / BLOCK_SIZE] * (j % 26);
        }
        for (int j = 0; j < BLOCK_SIZE; j++) {
            msg->message[i + j] = block[j];
        }
    }
}

void decrypt(message_t *msg) {
    for (int i = 0; i < MESSAGE_SIZE; i += BLOCK_SIZE) {
        char block[BLOCK_SIZE];
        for (int j = 0; j < BLOCK_SIZE; j++) {
            block[j] = msg->message[i + j];
        }
        for (int j = 0; j < BLOCK_SIZE; j++) {
            block[j] = block[j] - msg->key[i / BLOCK_SIZE] * (j % 26);
        }
        for (int j = 0; j < BLOCK_SIZE; j++) {
            msg->message[i + j] = block[j];
        }
    }
}