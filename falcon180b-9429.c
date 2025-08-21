//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 256
#define MAX_MESSAGE_SIZE 1024

typedef struct {
    int key_size;
    char key[MAX_KEY_SIZE];
    int message_size;
    char message[MAX_MESSAGE_SIZE];
} encryption_context;

void generate_key(char* key, int size) {
    for (int i = 0; i < size; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[size] = '\0';
}

void encrypt_message(encryption_context* ctx) {
    for (int i = 0; i < ctx->message_size; i++) {
        ctx->message[i] = toupper(ctx->message[i]);
    }
    for (int i = 0; i < ctx->message_size; i++) {
        ctx->message[i] = ctx->message[i] + ctx->key[i % ctx->key_size];
    }
}

void decrypt_message(encryption_context* ctx) {
    for (int i = 0; i < ctx->message_size; i++) {
        ctx->message[i] = ctx->message[i] - ctx->key[i % ctx->key_size];
    }
    for (int i = 0; i < ctx->message_size; i++) {
        ctx->message[i] = tolower(ctx->message[i]);
    }
}

int main() {
    encryption_context ctx;
    ctx.key_size = MAX_KEY_SIZE;
    ctx.message_size = MAX_MESSAGE_SIZE;
    generate_key(ctx.key, ctx.key_size);
    printf("Enter message: ");
    scanf("%[^\n]", ctx.message);
    encrypt_message(&ctx);
    printf("Encrypted message: %s\n", ctx.message);
    decrypt_message(&ctx);
    printf("Decrypted message: %s\n", ctx.message);
    return 0;
}