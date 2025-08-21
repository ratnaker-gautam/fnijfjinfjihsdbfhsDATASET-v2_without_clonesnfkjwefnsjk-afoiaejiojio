//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000
#define MAX_ENCRYPTED_MESSAGE_LENGTH (MAX_MESSAGE_LENGTH * 2)

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    char message[MAX_MESSAGE_LENGTH];
    int message_length;
    char encrypted_message[MAX_ENCRYPTED_MESSAGE_LENGTH];
    int encrypted_message_length;
} EncryptionContext;

void generate_random_key(EncryptionContext *context) {
    const char alphanumeric_chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    srand(time(NULL));
    int i;
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        context->key[i] = alphanumeric_chars[rand() % strlen(alphanumeric_chars)];
    }
    context->key_length = MAX_KEY_LENGTH;
}

void encrypt_message(EncryptionContext *context) {
    int i;
    for (i = 0; i < context->message_length; i++) {
        context->encrypted_message[i * 2] = context->key[i % context->key_length];
        context->encrypted_message[i * 2 + 1] = context->message[i];
    }
    context->encrypted_message_length = context->message_length * 2;
}

void decrypt_message(EncryptionContext *context) {
    int i;
    for (i = 0; i < context->encrypted_message_length; i += 2) {
        context->message[i / 2] = context->encrypted_message[i + 1] ^ context->key[i / 2];
    }
    context->message_length = context->encrypted_message_length / 2;
}

int main() {
    EncryptionContext context;
    generate_random_key(&context);
    printf("Key: %s\n", context.key);
    printf("Enter message to encrypt: ");
    scanf("%s", context.message);
    encrypt_message(&context);
    printf("Encrypted message: %s\n", context.encrypted_message);
    decrypt_message(&context);
    printf("Decrypted message: %s\n", context.message);
    return 0;
}