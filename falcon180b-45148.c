//Falcon-180B DATASET v1.0 Category: Encryption ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 256
#define MAX_TEXT_LENGTH 1000000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char text[MAX_TEXT_LENGTH];
    char encrypted_text[MAX_TEXT_LENGTH];
} EncryptionContext;

void InitializeEncryptionContext(EncryptionContext* context) {
    memset(context->key, 0, MAX_KEY_LENGTH);
    memset(context->text, 0, MAX_TEXT_LENGTH);
    memset(context->encrypted_text, 0, MAX_TEXT_LENGTH);
}

void SetKey(EncryptionContext* context, const char* key) {
    strncpy(context->key, key, MAX_KEY_LENGTH - 1);
}

void SetText(EncryptionContext* context, const char* text) {
    strncpy(context->text, text, MAX_TEXT_LENGTH - 1);
}

void Encrypt(EncryptionContext* context) {
    int key_index = 0;
    int text_index = 0;
    int encrypted_index = 0;

    while (context->text[text_index]) {
        if (isalpha(context->text[text_index])) {
            context->encrypted_text[encrypted_index] = context->key[key_index] + context->text[text_index] - 'a';
            key_index = (key_index + 1) % strlen(context->key);
        } else {
            context->encrypted_text[encrypted_index] = context->text[text_index];
        }

        encrypted_index++;
        text_index++;
    }

    context->encrypted_text[encrypted_index] = '\0';
}

void Decrypt(EncryptionContext* context) {
    int key_index = 0;
    int encrypted_index = 0;
    int text_index = 0;

    while (context->encrypted_text[encrypted_index]) {
        if (isalpha(context->encrypted_text[encrypted_index])) {
            context->text[text_index] = 'a' + context->encrypted_text[encrypted_index] - context->key[key_index];
            key_index = (key_index + 1) % strlen(context->key);
        } else {
            context->text[text_index] = context->encrypted_text[encrypted_index];
        }

        encrypted_index++;
        text_index++;
    }

    context->text[text_index] = '\0';
}

int main() {
    EncryptionContext context;
    InitializeEncryptionContext(&context);

    SetKey(&context, "MySecretKey");
    SetText(&context, "Hello, world!");

    Encrypt(&context);

    printf("Encrypted text: %s\n", context.encrypted_text);

    Decrypt(&context);

    printf("Decrypted text: %s\n", context.text);

    return 0;
}