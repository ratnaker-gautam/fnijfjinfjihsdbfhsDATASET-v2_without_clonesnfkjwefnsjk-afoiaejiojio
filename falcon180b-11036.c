//Falcon-180B DATASET v1.0 Category: Encryption ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_KEY_LENGTH 32
#define MAX_TEXT_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char text[MAX_TEXT_LENGTH];
    char encrypted_text[MAX_TEXT_LENGTH];
} encryption_context;

void generate_key(char* key, int length) {
    for (int i = 0; i < length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[length] = '\0';
}

void encrypt(encryption_context* context) {
    int key_length = strlen(context->key);
    int text_length = strlen(context->text);

    for (int i = 0; i < text_length; i++) {
        char text_char = tolower(context->text[i]);
        char key_char = tolower(context->key[i % key_length]);

        context->encrypted_text[i] = (text_char + key_char - 'a' + 26) % 26 + 'a';
    }
}

void decrypt(encryption_context* context) {
    int key_length = strlen(context->key);
    int text_length = strlen(context->encrypted_text);

    for (int i = 0; i < text_length; i++) {
        char encrypted_char = tolower(context->encrypted_text[i]);
        char key_char = tolower(context->key[i % key_length]);

        context->text[i] = (encrypted_char - key_char - 'a' + 26) % 26 + 'a';
    }
}

int main() {
    encryption_context context;

    generate_key(context.key, MAX_KEY_LENGTH);
    printf("Key: %s\n", context.key);

    printf("Enter text to encrypt: ");
    fgets(context.text, MAX_TEXT_LENGTH, stdin);

    encrypt(&context);

    printf("Encrypted text: %s\n", context.encrypted_text);

    decrypt(&context);

    printf("Decrypted text: %s\n", context.text);

    return 0;
}