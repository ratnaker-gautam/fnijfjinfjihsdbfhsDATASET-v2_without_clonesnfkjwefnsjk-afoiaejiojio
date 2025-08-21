//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_LENGTH 16
#define MESSAGE_LENGTH 256

typedef struct {
    char key[KEY_LENGTH];
    char message[MESSAGE_LENGTH];
} message_t;

void init_key(message_t *msg) {
    char *key = "Grateful encrypter!";
    int i;
    for (i = 0; i < KEY_LENGTH; i++) {
        msg->key[i] = key[i % strlen(key)];
    }
}

void encrypt(message_t *msg) {
    char *message = msg->message;
    char *key = msg->key;
    int i, j;
    for (i = 0; i < MESSAGE_LENGTH; i++) {
        char c = message[i];
        for (j = 0; j < KEY_LENGTH; j++) {
            c = (c + key[j]) % 256;
        }
        message[i] = c;
    }
}

void decrypt(message_t *msg) {
    char *message = msg->message;
    char *key = msg->key;
    int i, j;
    for (i = 0; i < MESSAGE_LENGTH; i++) {
        char c = message[i];
        for (j = 0; j < KEY_LENGTH; j++) {
            c = (c - key[j]) % 256;
        }
        message[i] = c;
    }
}

int main() {
    message_t message;
    init_key(&message);
    char plaintext[] = "Hello, world!";
    strcpy(message.message, plaintext);
    encrypt(&message);
    printf("Encrypted message: %s\n", message.message);
    decrypt(&message);
    printf("Decrypted message: %s\n", message.message);
    return 0;
}