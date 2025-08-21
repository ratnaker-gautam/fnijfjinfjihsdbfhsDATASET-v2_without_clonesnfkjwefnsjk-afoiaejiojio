//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_KEY_LENGTH 20
#define MAX_MESSAGE_LENGTH 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
} EncryptionContext;

void generate_key(char *key, int length) {
    for (int i = 0; i < length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[length] = '\0';
}

void encrypt(EncryptionContext *context) {
    int key_length = strlen(context->key);
    for (int i = 0; i < strlen(context->message); i++) {
        context->message[i] = context->message[i] + context->key[i % key_length];
        if (context->message[i] > 'z') {
            context->message[i] = context->message[i] - 26;
        }
    }
}

void decrypt(EncryptionContext *context) {
    int key_length = strlen(context->key);
    for (int i = 0; i < strlen(context->message); i++) {
        context->message[i] = context->message[i] - context->key[i % key_length];
        if (context->message[i] < 'a') {
            context->message[i] = context->message[i] + 26;
        }
    }
}

int main() {
    EncryptionContext context;
    generate_key(context.key, MAX_KEY_LENGTH);
    printf("Enter a message to encrypt: ");
    scanf("%s", context.message);
    printf("Encrypted message: %s\n", context.message);
    encrypt(&context);
    printf("Encrypted message: %s\n", context.message);
    decrypt(&context);
    printf("Decrypted message: %s\n", context.message);
    return 0;
}