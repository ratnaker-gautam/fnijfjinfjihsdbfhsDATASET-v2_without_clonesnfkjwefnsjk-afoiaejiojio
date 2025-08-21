//Falcon-180B DATASET v1.0 Category: Encryption ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 256
#define MAX_TEXT_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    char text[MAX_TEXT_LENGTH];
    int text_length;
} EncryptionContext;

void generate_key(EncryptionContext* ctx) {
    ctx->key_length = rand() % MAX_KEY_LENGTH + 1;
    for (int i = 0; i < ctx->key_length; i++) {
        ctx->key[i] = rand() % 26 + 'a';
    }
}

void generate_text(EncryptionContext* ctx) {
    ctx->text_length = rand() % MAX_TEXT_LENGTH + 1;
    for (int i = 0; i < ctx->text_length; i++) {
        ctx->text[i] = rand() % 26 + 'a';
    }
}

void encrypt(EncryptionContext* ctx) {
    for (int i = 0; i < ctx->text_length; i++) {
        ctx->text[i] = ctx->text[i] + ctx->key[i % ctx->key_length];
        if (ctx->text[i] > 'z') {
            ctx->text[i] = ctx->text[i] - 26;
        }
    }
}

void decrypt(EncryptionContext* ctx) {
    for (int i = 0; i < ctx->text_length; i++) {
        ctx->text[i] = ctx->text[i] - ctx->key[i % ctx->key_length];
        if (ctx->text[i] < 'a') {
            ctx->text[i] = ctx->text[i] + 26;
        }
    }
}

void print_encryption_context(EncryptionContext* ctx) {
    printf("Key: ");
    for (int i = 0; i < ctx->key_length; i++) {
        printf("%c", ctx->key[i]);
    }
    printf("\n");
    printf("Text: ");
    for (int i = 0; i < ctx->text_length; i++) {
        printf("%c", ctx->text[i]);
    }
    printf("\n");
}

int main() {
    EncryptionContext ctx;
    generate_key(&ctx);
    generate_text(&ctx);

    printf("Original Text: ");
    print_encryption_context(&ctx);

    encrypt(&ctx);

    printf("Encrypted Text: ");
    print_encryption_context(&ctx);

    decrypt(&ctx);

    printf("Decrypted Text: ");
    print_encryption_context(&ctx);

    return 0;
}