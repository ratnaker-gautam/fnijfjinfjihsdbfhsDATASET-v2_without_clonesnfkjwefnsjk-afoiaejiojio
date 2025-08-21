//Falcon-180B DATASET v1.0 Category: Encryption ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 64
#define MAX_MESSAGE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    char message[MAX_MESSAGE_LENGTH];
    int message_length;
} encryption_context;

void generate_key(char* key, int length) {
    for(int i = 0; i < length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[length] = '\0';
}

void encrypt(encryption_context* context) {
    int key_index = 0;
    for(int i = 0; i < context->message_length; i++) {
        if(isalpha(context->message[i])) {
            context->message[i] = context->key[key_index] + context->message[i];
            if(context->message[i] > 'z') {
                context->message[i] -= 26;
            }
            key_index = (key_index + 1) % context->key_length;
        } else {
            context->message[i] = context->message[i];
        }
    }
}

void decrypt(encryption_context* context) {
    int key_index = 0;
    for(int i = 0; i < context->message_length; i++) {
        if(isalpha(context->message[i])) {
            context->message[i] = 'a' + (context->message[i] - context->key[key_index]);
            key_index = (key_index + 1) % context->key_length;
        } else {
            context->message[i] = context->message[i];
        }
    }
}

int main() {
    encryption_context context;
    printf("Enter the message to encrypt: ");
    fgets(context.message, MAX_MESSAGE_LENGTH, stdin);
    context.message_length = strlen(context.message);
    printf("Enter the encryption key: ");
    fgets(context.key, MAX_KEY_LENGTH, stdin);
    context.key_length = strlen(context.key);

    if(context.key_length > context.message_length) {
        printf("Error: key length must be less than or equal to message length.\n");
        return 1;
    }

    generate_key(context.key, context.key_length);

    encrypt(&context);

    printf("Encrypted message: %s\n", context.message);

    decrypt(&context);

    printf("Decrypted message: %s\n", context.message);

    return 0;
}