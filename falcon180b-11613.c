//Falcon-180B DATASET v1.0 Category: Encryption ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_KEY_LENGTH 256
#define MAX_TEXT_LENGTH 10000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    char *text;
    int text_length;
} EncryptionContext;

EncryptionContext *EncryptionContext_new(const char *key) {
    EncryptionContext *context = malloc(sizeof(EncryptionContext));
    strncpy(context->key, key, MAX_KEY_LENGTH - 1);
    context->key_length = strlen(key);
    context->text = NULL;
    context->text_length = 0;
    return context;
}

void EncryptionContext_free(EncryptionContext *context) {
    if (context->text!= NULL) {
        free(context->text);
    }
    free(context);
}

void EncryptionContext_setText(EncryptionContext *context, const char *text) {
    if (context->text!= NULL) {
        free(context->text);
    }
    context->text = strdup(text);
    context->text_length = strlen(text);
}

void EncryptionContext_encrypt(EncryptionContext *context) {
    char *key = context->key;
    int key_length = context->key_length;
    char *text = context->text;
    int text_length = context->text_length;
    int i, j;
    for (i = 0, j = 0; i < text_length; i++) {
        char c = tolower(text[i]);
        if (isalpha(c)) {
            c = (c - 'a' + key_length) % 26 + 'a';
        }
        text[j++] = c;
    }
    text[j] = '\0';
}

void EncryptionContext_decrypt(EncryptionContext *context) {
    char *key = context->key;
    int key_length = context->key_length;
    char *text = context->text;
    int text_length = context->text_length;
    int i, j;
    for (i = 0, j = 0; i < text_length; i++) {
        char c = tolower(text[i]);
        if (isalpha(c)) {
            c = (c - 'a' - key_length + 26) % 26 + 'a';
        }
        text[j++] = c;
    }
    text[j] = '\0';
}

void EncryptionContext_print(EncryptionContext *context) {
    printf("Key: %s\n", context->key);
    printf("Text: %s\n", context->text);
}

int main() {
    srand(time(NULL));
    char key[MAX_KEY_LENGTH];
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }
    EncryptionContext *context = EncryptionContext_new(key);
    EncryptionContext_setText(context, "Hello, world!");
    EncryptionContext_encrypt(context);
    EncryptionContext_print(context);
    EncryptionContext_decrypt(context);
    EncryptionContext_print(context);
    EncryptionContext_free(context);
    return 0;
}