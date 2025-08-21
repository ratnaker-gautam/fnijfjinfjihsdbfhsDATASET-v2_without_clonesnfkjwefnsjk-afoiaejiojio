//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 32
#define MAX_TEXT_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char text[MAX_TEXT_LENGTH];
    char encrypted_text[MAX_TEXT_LENGTH];
} EncryptionContext;

void generateKey(EncryptionContext *context) {
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        context->key[i] = rand() % 26 + 'a';
    }
    context->key[MAX_KEY_LENGTH - 1] = '\0';
}

void encrypt(EncryptionContext *context) {
    for (int i = 0; i < strlen(context->text); i++) {
        char c = tolower(context->text[i]);
        if (isalpha(c)) {
            c = (c - 'a' + context->key[i % strlen(context->key)]) % 26 + 'a';
        }
        context->encrypted_text[i] = c;
    }
    context->encrypted_text[strlen(context->text)] = '\0';
}

void decrypt(EncryptionContext *context) {
    for (int i = 0; i < strlen(context->encrypted_text); i++) {
        char c = tolower(context->encrypted_text[i]);
        if (isalpha(c)) {
            c = (c - context->key[i % strlen(context->key)] + 'a') % 26 + 'a';
        }
        context->text[i] = c;
    }
    context->text[strlen(context->encrypted_text)] = '\0';
}

int main() {
    EncryptionContext context;
    generateKey(&context);

    printf("Enter the text to be encrypted: ");
    scanf("%s", context.text);

    encrypt(&context);

    printf("Encrypted text: %s\n", context.encrypted_text);

    printf("Enter the encrypted text to be decrypted: ");
    scanf("%s", context.encrypted_text);

    decrypt(&context);

    printf("Decrypted text: %s\n", context.text);

    return 0;
}