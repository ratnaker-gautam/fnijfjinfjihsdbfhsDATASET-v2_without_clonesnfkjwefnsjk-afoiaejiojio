//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    char message[MAX_MESSAGE_LENGTH];
    int message_length;
    char encrypted_message[MAX_MESSAGE_LENGTH + 1];
} EncryptionContext;

void initialize_key(EncryptionContext *context) {
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        context->key[i] = rand() % 26 + 'A';
    }
    context->key_length = MAX_KEY_LENGTH;
}

void initialize_message(EncryptionContext *context) {
    for (int i = 0; i < MAX_MESSAGE_LENGTH; i++) {
        context->message[i] = rand() % 26 + 'A';
    }
    context->message_length = MAX_MESSAGE_LENGTH;
}

void encrypt(EncryptionContext *context) {
    for (int i = 0; i < context->message_length; i++) {
        if (isalpha(context->message[i])) {
            context->message[i] = context->key[i % context->key_length];
        }
    }
    context->encrypted_message[context->message_length] = '\0';
    strcpy(context->encrypted_message, context->message);
}

void decrypt(EncryptionContext *context) {
    for (int i = 0; i < context->message_length; i++) {
        if (isalpha(context->message[i])) {
            context->message[i] = 'A' + (context->key[i % context->key_length] - 'A' - 1) % 26;
        }
    }
    context->encrypted_message[context->message_length] = '\0';
    strcpy(context->encrypted_message, context->message);
}

int main() {
    EncryptionContext context;
    initialize_key(&context);
    initialize_message(&context);

    printf("Original message: %s\n", context.message);
    printf("Encrypted message: %s\n", context.encrypted_message);
    printf("Decrypted message: %s\n", context.message);

    return 0;
}