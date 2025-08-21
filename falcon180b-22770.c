//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_SIZE 100
#define MAX_MESSAGE_SIZE 1000
#define MAX_ENCRYPTED_MESSAGE_SIZE (MAX_MESSAGE_SIZE * 2)

typedef struct {
    char key[MAX_KEY_SIZE];
    int key_size;
    char message[MAX_MESSAGE_SIZE];
    int message_size;
    char encrypted_message[MAX_ENCRYPTED_MESSAGE_SIZE];
    int encrypted_message_size;
} EncryptionContext;

void generate_random_key(EncryptionContext *context) {
    srand(time(NULL));
    for (int i = 0; i < MAX_KEY_SIZE; i++) {
        context->key[i] = rand() % 26 + 'A';
    }
    context->key_size = MAX_KEY_SIZE;
}

void generate_random_message(EncryptionContext *context) {
    srand(time(NULL));
    for (int i = 0; i < MAX_MESSAGE_SIZE; i++) {
        context->message[i] = rand() % 26 + 'A';
    }
    context->message_size = MAX_MESSAGE_SIZE;
}

void encrypt_message(EncryptionContext *context) {
    int i = 0;
    for (int j = 0; j < context->message_size; j++) {
        context->encrypted_message[i] = context->key[j % context->key_size];
        i++;
    }
    context->encrypted_message_size = context->message_size * 2;
}

void decrypt_message(EncryptionContext *context) {
    int i = 0;
    for (int j = 0; j < context->encrypted_message_size; j++) {
        context->message[i] = context->encrypted_message[j];
        i++;
    }
    context->message_size = context->encrypted_message_size / 2;
}

int main() {
    EncryptionContext context;
    generate_random_key(&context);
    generate_random_message(&context);
    encrypt_message(&context);
    printf("Encrypted message: %s\n", context.encrypted_message);
    decrypt_message(&context);
    printf("Decrypted message: %s\n", context.message);
    return 0;
}