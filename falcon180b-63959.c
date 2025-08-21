//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 256
#define MAX_MESSAGE_LENGTH 1024
#define MAX_CIPHER_LENGTH (MAX_MESSAGE_LENGTH + 1)

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    char message[MAX_MESSAGE_LENGTH];
    int message_length;
    char cipher[MAX_CIPHER_LENGTH];
    int cipher_length;
} CipherContext;

void generate_key(CipherContext *context) {
    int i;
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        context->key[i] = rand() % 26 + 'a';
    }
    context->key_length = MAX_KEY_LENGTH;
}

void generate_message(CipherContext *context) {
    int i;
    for (i = 0; i < MAX_MESSAGE_LENGTH; i++) {
        context->message[i] = rand() % 26 + 'a';
    }
    context->message_length = rand() % MAX_MESSAGE_LENGTH + 1;
}

void encrypt(CipherContext *context) {
    int i, j;
    for (i = 0, j = 0; i < context->message_length; i++) {
        char c = tolower(context->message[i]);
        if (isalpha(c)) {
            int k = tolower(context->key[j % context->key_length]) - 'a';
            context->cipher[i] = (c - 'a' + k) % 26 + 'a';
            j++;
        } else {
            context->cipher[i] = context->message[i];
        }
    }
    context->cipher[context->message_length] = '\0';
    context->cipher_length = strlen(context->cipher);
}

void decrypt(CipherContext *context) {
    int i, j;
    for (i = 0, j = 0; i < context->cipher_length; i++) {
        char c = tolower(context->cipher[i]);
        if (isalpha(c)) {
            int k = tolower(context->key[j % context->key_length]) - 'a';
            context->message[i] = (c - 'a' - k + 26) % 26 + 'a';
            j++;
        } else {
            context->message[i] = context->cipher[i];
        }
    }
    context->message[context->cipher_length] = '\0';
    context->message_length = strlen(context->message);
}

int main() {
    CipherContext context;
    generate_key(&context);
    generate_message(&context);
    encrypt(&context);
    printf("Encrypted message: %s\n", context.cipher);
    decrypt(&context);
    printf("Decrypted message: %s\n", context.message);
    return 0;
}