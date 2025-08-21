//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_KEY_LENGTH 64
#define MAX_MESSAGE_LENGTH 1024
#define MAX_CIPHER_LENGTH (MAX_MESSAGE_LENGTH + 1)

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    char message[MAX_MESSAGE_LENGTH];
    int message_length;
    char cipher[MAX_CIPHER_LENGTH];
    int cipher_length;
} message_t;

message_t generate_random_message() {
    message_t message = {0};
    message.key_length = rand() % MAX_KEY_LENGTH + 1;
    message.message_length = rand() % MAX_MESSAGE_LENGTH + 1;
    message.cipher_length = message.message_length + 1;

    srand(time(NULL));
    for (int i = 0; i < message.key_length; i++) {
        message.key[i] = rand() % 26 + 'a';
    }

    for (int i = 0; i < message.message_length; i++) {
        message.message[i] = rand() % 26 + 'a';
    }

    return message;
}

void generate_cipher(message_t *message) {
    for (int i = 0; i < message->message_length; i++) {
        message->cipher[i] = message->message[i] ^ message->key[i % message->key_length];
    }
}

int main() {
    message_t message = generate_random_message();
    generate_cipher(&message);

    printf("Key: %s\n", message.key);
    printf("Message: %s\n", message.message);
    printf("Cipher: %s\n", message.cipher);

    return 0;
}