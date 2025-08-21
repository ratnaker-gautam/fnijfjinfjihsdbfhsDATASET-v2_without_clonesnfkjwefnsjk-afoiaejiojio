//Falcon2-11B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 1024
#define MAX_MSG_SIZE 1024

typedef struct {
    char key[MAX_KEY_SIZE];
    char msg[MAX_MSG_SIZE];
} Message;

void encrypt(Message *message) {
    int keyIndex = 0;
    int msgIndex = 0;
    while (keyIndex < strlen(message->key)) {
        while (msgIndex < strlen(message->msg)) {
            char c = message->msg[msgIndex];
            message->msg[msgIndex] = message->key[keyIndex];
            keyIndex++;
            msgIndex++;
        }
        keyIndex = 0;
        msgIndex = 0;
    }
}

void decrypt(Message *message) {
    int keyIndex = 0;
    int msgIndex = 0;
    while (keyIndex < strlen(message->key)) {
        while (msgIndex < strlen(message->msg)) {
            char c = message->msg[msgIndex];
            message->msg[msgIndex] = message->key[keyIndex];
            keyIndex++;
            msgIndex++;
        }
        keyIndex = 0;
        msgIndex = 0;
    }
}

int main() {
    Message message1;
    strcpy(message1.key, "hello");
    strcpy(message1.msg, "world");

    encrypt(&message1);

    Message message2;
    strcpy(message2.key, "world");
    strcpy(message2.msg, "hello");

    decrypt(&message2);

    printf("Encrypted Message: %s\n", message1.msg);
    printf("Decrypted Message: %s\n", message2.msg);

    return 0;
}