//Falcon-180B DATASET v1.0 Category: Encryption ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_TEXT_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    char text[MAX_TEXT_LENGTH];
    int text_length;
    char encrypted_text[MAX_TEXT_LENGTH];
    int encrypted_text_length;
} EncryptionContext;

void generate_random_key(EncryptionContext *context) {
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        context->key[i] = 'A' + rand() % 26;
    }
    context->key_length = MAX_KEY_LENGTH;
}

void encrypt(EncryptionContext *context) {
    for (int i = 0; i < context->text_length; i++) {
        context->encrypted_text[i] = context->text[i] ^ context->key[i % context->key_length];
    }
    context->encrypted_text_length = context->text_length;
}

void decrypt(EncryptionContext *context) {
    for (int i = 0; i < context->encrypted_text_length; i++) {
        context->text[i] = context->encrypted_text[i] ^ context->key[i % context->key_length];
    }
    context->text_length = context->encrypted_text_length;
}

int main() {
    EncryptionContext context;
    generate_random_key(&context);

    printf("Enter the text to encrypt: ");
    scanf("%s", context.text);
    context.text_length = strlen(context.text);

    encrypt(&context);

    printf("Encrypted text: %s\n", context.encrypted_text);

    decrypt(&context);

    printf("Decrypted text: %s\n", context.text);

    return 0;
}