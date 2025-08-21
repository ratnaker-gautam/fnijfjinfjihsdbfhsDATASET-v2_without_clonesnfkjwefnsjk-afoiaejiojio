//Falcon-180B DATASET v1.0 Category: Encryption ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 16
#define MAX_MESSAGE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH + 1];
    char message[MAX_MESSAGE_LENGTH + 1];
} encryption_context_t;

void generate_random_key(char *key) {
    const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    for (int i = 0; i < MAX_KEY_LENGTH; ++i) {
        key[i] = charset[rand() % strlen(charset)];
    }
    key[MAX_KEY_LENGTH] = '\0';
}

void encrypt_message(encryption_context_t *context) {
    char *key = context->key;
    char *message = context->message;
    int message_length = strlen(message);

    for (int i = 0; i < message_length; ++i) {
        char c = message[i];
        if (isalpha(c)) {
            c = (c - 'A' + (int)key[i % strlen(key)]) % 26 + 'A';
        } else if (isdigit(c)) {
            c = (c - '0' + (int)key[i % strlen(key)]) % 10 + '0';
        }
        message[i] = c;
    }
}

void decrypt_message(encryption_context_t *context) {
    char *key = context->key;
    char *message = context->message;
    int message_length = strlen(message);

    for (int i = 0; i < message_length; ++i) {
        char c = message[i];
        if (isalpha(c)) {
            c = (c - (int)key[i % strlen(key)] + 26) % 26 + 'A';
        } else if (isdigit(c)) {
            c = (c - (int)key[i % strlen(key)] + 10) % 10 + '0';
        }
        message[i] = c;
    }
}

int main() {
    encryption_context_t context;
    generate_random_key(context.key);

    printf("Enter a message to encrypt: ");
    scanf("%s", context.message);

    encrypt_message(&context);
    printf("Encrypted message: %s\n", context.message);

    decrypt_message(&context);
    printf("Decrypted message: %s\n", context.message);

    return 0;
}