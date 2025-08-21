//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 32
#define MAX_MESSAGE_LENGTH 1024
#define ALPHABET_LENGTH 26
#define BASE 97

typedef struct {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    char encrypted_message[MAX_MESSAGE_LENGTH];
} EncryptionContext;

void generate_key(EncryptionContext *context) {
    char key[MAX_KEY_LENGTH] = {0};
    int i;
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = rand() % 26 + BASE;
    }
    strcpy(context->key, key);
}

void encrypt_message(EncryptionContext *context) {
    int i, j;
    for (i = 0, j = 0; i < strlen(context->message); i++) {
        if (isalpha(context->message[i])) {
            context->encrypted_message[j++] = toupper(context->message[i]) + context->key[i % MAX_KEY_LENGTH];
        } else {
            context->encrypted_message[j++] = context->message[i];
        }
    }
    context->encrypted_message[j] = 0;
}

void decrypt_message(EncryptionContext *context) {
    int i, j;
    for (i = 0, j = 0; i < strlen(context->encrypted_message); i++) {
        if (isalpha(context->encrypted_message[i])) {
            context->message[j++] = tolower(context->encrypted_message[i] - context->key[i % MAX_KEY_LENGTH]);
        } else {
            context->message[j++] = context->encrypted_message[i];
        }
    }
    context->message[j] = 0;
}

int main() {
    EncryptionContext context;
    generate_key(&context);
    printf("Key: %s\n", context.key);
    printf("Enter a message to encrypt: ");
    fgets(context.message, MAX_MESSAGE_LENGTH, stdin);
    encrypt_message(&context);
    printf("Encrypted message: %s\n", context.encrypted_message);
    decrypt_message(&context);
    printf("Decrypted message: %s\n", context.message);
    return 0;
}