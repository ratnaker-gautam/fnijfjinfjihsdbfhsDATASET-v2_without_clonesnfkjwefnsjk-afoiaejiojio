//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_LENGTH 32
#define MAX_MESSAGE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    char encrypted_message[MAX_MESSAGE_LENGTH + 1];
} Message;

void generate_random_key(char *key) {
    int i;
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[MAX_KEY_LENGTH - 1] = '\0';
}

void encrypt_message(Message *message) {
    int i, j, k;
    for (i = 0, j = 0; i < strlen(message->message); i++) {
        if (isalpha(message->message[i])) {
            message->encrypted_message[j++] = (char) ((message->message[i] - 'A' + message->key[i % strlen(message->key)] - 1) % 26 + 'A');
        } else {
            message->encrypted_message[j++] = message->message[i];
        }
    }
    message->encrypted_message[j] = '\0';
}

void decrypt_message(Message *message) {
    int i, j, k;
    for (i = 0, j = 0; i < strlen(message->encrypted_message); i++) {
        if (isalpha(message->encrypted_message[i])) {
            for (k = 0; k < strlen(message->key); k++) {
                if (message->key[k] == message->encrypted_message[i]) {
                    message->message[j++] = (char) ((k + 1) % 26 + 'A');
                    break;
                }
            }
        } else {
            message->message[j++] = message->encrypted_message[i];
        }
    }
    message->message[j] = '\0';
}

int main() {
    Message message;
    srand(time(NULL));
    generate_random_key(message.key);
    printf("Key: %s\n", message.key);
    printf("Enter message to encrypt: ");
    scanf("%s", message.message);
    encrypt_message(&message);
    printf("Encrypted message: %s\n", message.encrypted_message);
    printf("Enter encrypted message to decrypt: ");
    scanf("%s", message.encrypted_message);
    decrypt_message(&message);
    printf("Decrypted message: %s\n", message.message);
    return 0;
}