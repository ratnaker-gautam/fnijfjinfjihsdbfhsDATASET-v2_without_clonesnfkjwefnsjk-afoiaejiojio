//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define KEY_LENGTH 16
#define MESSAGE_LENGTH 32

typedef struct {
    char key[KEY_LENGTH];
    char message[MESSAGE_LENGTH];
} message_t;

void init_key(message_t *message) {
    int i;
    for (i = 0; i < KEY_LENGTH; i++) {
        message->key[i] = rand() % 26 + 'a';
    }
}

void encrypt(message_t *message) {
    int i, j, k;
    for (i = 0; i < MESSAGE_LENGTH; i++) {
        for (j = 0; j < KEY_LENGTH; j++) {
            k = message->key[j] - 'a';
            message->message[i] = message->message[i] + k * (message->message[i] < 'a' ? 26 : -26);
        }
    }
}

void decrypt(message_t *message) {
    int i, j, k;
    for (i = 0; i < MESSAGE_LENGTH; i++) {
        for (j = 0; j < KEY_LENGTH; j++) {
            k = message->key[j] - 'a';
            message->message[i] = message->message[i] - k * (message->message[i] > 'z' ? -26 : 26);
        }
    }
}

int main() {
    message_t message;
    init_key(&message);
    encrypt(&message);
    printf("Encrypted message: %s\n", message.message);
    decrypt(&message);
    printf("Decrypted message: %s\n", message.message);
    return 0;
}