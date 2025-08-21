//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 16
#define MAX_MESSAGE_SIZE 1024

typedef struct {
    int key_size;
    char key[MAX_KEY_SIZE];
    int message_size;
    char message[MAX_MESSAGE_SIZE];
    char encrypted_message[MAX_MESSAGE_SIZE];
    char decrypted_message[MAX_MESSAGE_SIZE];
} CryptographyContext;

void generate_key(CryptographyContext *context) {
    int i;
    for (i = 0; i < context->key_size; i++) {
        context->key[i] = rand() % 26 + 'a';
    }
    context->key[context->key_size] = '\0';
}

void encrypt(CryptographyContext *context) {
    int i;
    for (i = 0; i < context->message_size; i++) {
        context->encrypted_message[i] = context->key[i % context->key_size] ^ context->message[i];
    }
    context->encrypted_message[context->message_size] = '\0';
}

void decrypt(CryptographyContext *context) {
    int i;
    for (i = 0; i < context->message_size; i++) {
        context->decrypted_message[i] = context->key[i % context->key_size] ^ context->encrypted_message[i];
    }
    context->decrypted_message[context->message_size] = '\0';
}

int main() {
    CryptographyContext context;
    context.key_size = MAX_KEY_SIZE;
    context.message_size = strlen("Hello, World!");
    strcpy(context.message, "Hello, World!");
    generate_key(&context);
    encrypt(&context);
    printf("Encrypted message: %s\n", context.encrypted_message);
    decrypt(&context);
    printf("Decrypted message: %s\n", context.decrypted_message);
    return 0;
}