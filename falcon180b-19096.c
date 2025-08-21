//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 1024
#define MAX_MESSAGE_LENGTH 1024
#define MAX_CIPHER_LENGTH (MAX_MESSAGE_LENGTH + 1)

typedef struct {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    char cipher[MAX_CIPHER_LENGTH];
} encryption_context;

void generate_key(char* key, int length) {
    for (int i = 0; i < length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[length] = '\0';
}

void encrypt(encryption_context* context) {
    int key_index = 0;
    for (int i = 0; i < strlen(context->message); i++) {
        if (isalpha(context->message[i])) {
            context->cipher[i] = context->key[key_index] ^ context->message[i];
            key_index = (key_index + 1) % strlen(context->key);
        } else {
            context->cipher[i] = context->message[i];
        }
    }
    context->cipher[strlen(context->message)] = '\0';
}

void decrypt(encryption_context* context) {
    int key_index = 0;
    for (int i = 0; i < strlen(context->cipher); i++) {
        if (isalpha(context->cipher[i])) {
            context->message[i] = context->cipher[i] ^ context->key[key_index];
            key_index = (key_index + 1) % strlen(context->key);
        } else {
            context->message[i] = context->cipher[i];
        }
    }
    context->message[strlen(context->cipher)] = '\0';
}

int main() {
    encryption_context context;
    generate_key(context.key, strlen(context.key));
    printf("Enter a message to encrypt: ");
    fgets(context.message, MAX_MESSAGE_LENGTH, stdin);
    encrypt(&context);
    printf("Encrypted message: %s\n", context.cipher);
    decrypt(&context);
    printf("Decrypted message: %s\n", context.message);
    return 0;
}