//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    char message[MAX_MESSAGE_LENGTH];
    int message_length;
} CryptographyContext;

void generate_key(CryptographyContext *context) {
    int i;
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        context->key[i] = rand() % 26 + 'A';
    }
    context->key_length = MAX_KEY_LENGTH;
}

void generate_message(CryptographyContext *context) {
    int i;
    for (i = 0; i < MAX_MESSAGE_LENGTH; i++) {
        context->message[i] = rand() % 26 + 'A';
    }
    context->message_length = MAX_MESSAGE_LENGTH;
}

void encrypt(CryptographyContext *context) {
    int i, j;
    for (i = 0; i < context->message_length; i++) {
        context->message[i] = toupper(context->message[i]);
        for (j = 0; j < context->key_length; j++) {
            context->message[i] = context->message[i] + context->key[j] - 'A' + 1;
            if (context->message[i] > 'Z') {
                context->message[i] = context->message[i] - 26;
            }
        }
    }
}

void decrypt(CryptographyContext *context) {
    int i, j;
    for (i = 0; i < context->message_length; i++) {
        context->message[i] = toupper(context->message[i]);
        for (j = 0; j < context->key_length; j++) {
            context->message[i] = context->message[i] - context->key[j] + 'A' - 1;
            if (context->message[i] < 'A') {
                context->message[i] = context->message[i] + 26;
            }
        }
    }
}

int main() {
    CryptographyContext context;
    srand(time(NULL));
    generate_key(&context);
    generate_message(&context);
    printf("Original message: %s\n", context.message);
    encrypt(&context);
    printf("Encrypted message: %s\n", context.message);
    decrypt(&context);
    printf("Decrypted message: %s\n", context.message);
    return 0;
}