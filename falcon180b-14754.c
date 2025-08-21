//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_KEY_LENGTH 32
#define MAX_MESSAGE_LENGTH 256

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    char message[MAX_MESSAGE_LENGTH];
    int message_length;
} message_t;

void generate_key(char* key, int length) {
    for (int i = 0; i < length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[length] = '\0';
}

void encrypt(char* message, int length, char* key) {
    for (int i = 0; i < length; i++) {
        message[i] = message[i] + key[i % strlen(key)];
    }
}

void decrypt(char* message, int length, char* key) {
    for (int i = 0; i < length; i++) {
        message[i] = message[i] - key[i % strlen(key)];
    }
}

int main() {
    message_t message;
    srand(time(NULL));
    generate_key(message.key, MAX_KEY_LENGTH);
    printf("Key: %s\n", message.key);

    printf("Enter a message to encrypt: ");
    scanf("%s", message.message);
    message.message_length = strlen(message.message);

    encrypt(message.message, message.message_length, message.key);
    printf("Encrypted message: %s\n", message.message);

    printf("Enter the encrypted message to decrypt: ");
    scanf("%s", message.message);
    message.message_length = strlen(message.message);

    decrypt(message.message, message.message_length, message.key);
    printf("Decrypted message: %s\n", message.message);

    return 0;
}