//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 256
#define MAX_MESSAGE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
} Key;

typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    int message_length;
} Message;

void generate_key(Key* key) {
    int i;
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        key->key[i] = rand() % 26 + 'A';
    }
    key->key_length = i;
}

void generate_message(Message* message) {
    int i;
    for (i = 0; i < MAX_MESSAGE_LENGTH; i++) {
        message->message[i] = rand() % 26 + 'A';
    }
    message->message_length = i;
}

void encrypt(Key* key, Message* message) {
    int i, j;
    for (i = 0, j = 0; i < message->message_length; i++) {
        message->message[i] = (message->message[i] + key->key[j]) % 26 + 'A';
        j = (j + 1) % key->key_length;
    }
}

void decrypt(Key* key, Message* message) {
    int i, j;
    for (i = 0, j = 0; i < message->message_length; i++) {
        message->message[i] = (message->message[i] - key->key[j] + 26) % 26 + 'A';
        j = (j + 1) % key->key_length;
    }
}

int main() {
    Key key;
    Message message;

    generate_key(&key);
    generate_message(&message);

    printf("Key: %s\n", key.key);
    printf("Message: %s\n", message.message);

    encrypt(&key, &message);
    printf("Encrypted Message: %s\n", message.message);

    decrypt(&key, &message);
    printf("Decrypted Message: %s\n", message.message);

    return 0;
}