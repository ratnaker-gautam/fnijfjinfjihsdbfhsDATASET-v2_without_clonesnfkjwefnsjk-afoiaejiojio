//Falcon-180B DATASET v1.0 Category: Encryption ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000
#define ALPHABET_SIZE 26

typedef struct {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    char encrypted[MAX_MESSAGE_LENGTH];
    char decrypted[MAX_MESSAGE_LENGTH];
} EncryptionContext;

void generateRandomKey(EncryptionContext *context) {
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        context->key[i] = rand() % ALPHABET_SIZE + 'a';
    }
    context->key[MAX_KEY_LENGTH - 1] = '\0';
}

void encryptMessage(EncryptionContext *context) {
    for (int i = 0; i < strlen(context->message); i++) {
        int letterIndex = context->message[i] - 'a';
        int keyIndex = context->key[i % MAX_KEY_LENGTH] - 'a';
        int encryptedIndex = (letterIndex + keyIndex) % ALPHABET_SIZE;
        context->encrypted[i] = encryptedIndex + 'a';
    }
    context->encrypted[strlen(context->message)] = '\0';
}

void decryptMessage(EncryptionContext *context) {
    for (int i = 0; i < strlen(context->encrypted); i++) {
        int encryptedIndex = context->encrypted[i] - 'a';
        int keyIndex = context->key[i % MAX_KEY_LENGTH] - 'a';
        int letterIndex = (encryptedIndex - keyIndex + ALPHABET_SIZE) % ALPHABET_SIZE;
        context->decrypted[i] = letterIndex + 'a';
    }
    context->decrypted[strlen(context->encrypted)] = '\0';
}

int main() {
    EncryptionContext context;
    generateRandomKey(&context);
    printf("Key: %s\n", context.key);
    printf("Enter message to encrypt: ");
    scanf("%s", context.message);
    encryptMessage(&context);
    printf("Encrypted message: %s\n", context.encrypted);
    decryptMessage(&context);
    printf("Decrypted message: %s\n", context.decrypted);
    return 0;
}