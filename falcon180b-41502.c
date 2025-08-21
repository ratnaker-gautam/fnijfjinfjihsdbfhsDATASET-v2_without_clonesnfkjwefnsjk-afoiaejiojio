//Falcon-180B DATASET v1.0 Category: Encryption ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    char message[MAX_MESSAGE_LENGTH];
    int message_length;
} EncryptionContext;

void generate_random_key(char* key, int key_length) {
    const char alphanumeric[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    for (int i = 0; i < key_length; i++) {
        key[i] = alphanumeric[rand() % strlen(alphanumeric)];
    }
}

void encrypt_message(EncryptionContext* context) {
    for (int i = 0; i < context->message_length; i++) {
        char c = tolower(context->message[i]);
        if (isalpha(c)) {
            int index = c - 'a';
            context->message[i] = context->key[index % context->key_length];
        } else {
            context->message[i] = c;
        }
    }
}

void decrypt_message(EncryptionContext* context) {
    for (int i = 0; i < context->message_length; i++) {
        char c = context->message[i];
        int index = 0;
        while (context->key[index]!= c) {
            index++;
            if (index >= context->key_length) {
                index = 0;
            }
        }
        context->message[i] = index + 'a';
    }
}

int main() {
    EncryptionContext context;
    generate_random_key(context.key, MAX_KEY_LENGTH);
    printf("Key: %s\n", context.key);
    printf("Enter message to encrypt: ");
    fgets(context.message, MAX_MESSAGE_LENGTH, stdin);
    context.message_length = strlen(context.message);
    encrypt_message(&context);
    printf("Encrypted message: %s\n", context.message);
    decrypt_message(&context);
    printf("Decrypted message: %s\n", context.message);
    return 0;
}