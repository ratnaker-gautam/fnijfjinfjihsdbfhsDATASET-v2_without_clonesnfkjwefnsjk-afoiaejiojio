//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_KEY_LENGTH 256
#define MAX_MESSAGE_LENGTH 2048

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    char message[MAX_MESSAGE_LENGTH];
    int message_length;
    char encrypted_message[MAX_MESSAGE_LENGTH];
    int encrypted_message_length;
} EncryptionContext;

void generate_key(char* key, int key_length) {
    for (int i = 0; i < key_length; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

void encrypt_message(EncryptionContext* context) {
    for (int i = 0; i < context->message_length; i++) {
        char message_char = context->message[i];
        if (isalpha(message_char)) {
            context->encrypted_message[i] = (char) (((int) message_char - 65 + context->key[i % context->key_length] - 65) % 26 + 65);
        } else {
            context->encrypted_message[i] = message_char;
        }
    }
}

void decrypt_message(EncryptionContext* context) {
    for (int i = 0; i < context->encrypted_message_length; i++) {
        char encrypted_message_char = context->encrypted_message[i];
        if (isalpha(encrypted_message_char)) {
            context->message[i] = (char) (((int) encrypted_message_char - 65 - context->key[i % context->key_length] - 65 + 26) % 26 + 65);
        } else {
            context->message[i] = encrypted_message_char;
        }
    }
}

int main() {
    EncryptionContext context;
    generate_key(context.key, MAX_KEY_LENGTH);
    printf("Enter a message to encrypt: ");
    scanf("%s", context.message);
    context.message_length = strlen(context.message);
    encrypt_message(&context);
    printf("Encrypted message: %s\n", context.encrypted_message);
    printf("Enter the encrypted message to decrypt: ");
    scanf("%s", context.encrypted_message);
    context.encrypted_message_length = strlen(context.encrypted_message);
    decrypt_message(&context);
    printf("Decrypted message: %s\n", context.message);
    return 0;
}