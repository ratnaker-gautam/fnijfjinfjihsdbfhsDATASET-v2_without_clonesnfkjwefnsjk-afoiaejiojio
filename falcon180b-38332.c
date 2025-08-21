//Falcon-180B DATASET v1.0 Category: Encryption ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 32
#define MAX_MESSAGE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH + 1];
    int key_length;
    char message[MAX_MESSAGE_LENGTH + 1];
    int message_length;
} EncryptionContext;

void Encrypt(EncryptionContext* context) {
    int i, j;
    for (i = 0, j = 0; i < context->message_length; i++) {
        if (isalpha(context->message[i])) {
            context->message[i] = toupper(context->message[i]);
        }
        context->message[i] = context->message[i] + context->key[j];
        if (context->message[i] > 'Z') {
            context->message[i] = context->message[i] - 26;
        }
        j++;
        if (j >= context->key_length) {
            j = 0;
        }
    }
}

void Decrypt(EncryptionContext* context) {
    int i, j;
    for (i = 0, j = 0; i < context->message_length; i++) {
        if (isalpha(context->message[i])) {
            context->message[i] = toupper(context->message[i]);
        }
        context->message[i] = context->message[i] - context->key[j];
        if (context->message[i] < 'A') {
            context->message[i] = context->message[i] + 26;
        }
        j++;
        if (j >= context->key_length) {
            j = 0;
        }
    }
}

void GenerateKey(char* key, int key_length) {
    int i;
    for (i = 0; i < key_length; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[key_length] = '\0';
}

int main() {
    EncryptionContext context;
    char message[MAX_MESSAGE_LENGTH + 1] = "Hello, World!";
    int message_length = strlen(message);
    char key[MAX_KEY_LENGTH + 1];
    int key_length = rand() % MAX_KEY_LENGTH + 1;
    GenerateKey(key, key_length);
    printf("Key: %s\n", key);
    printf("Message: %s\n", message);
    Encrypt(&context);
    printf("Encrypted message: %s\n", context.message);
    Decrypt(&context);
    printf("Decrypted message: %s\n", context.message);
    return 0;
}