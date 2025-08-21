//Falcon-180B DATASET v1.0 Category: Encryption ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 256
#define MAX_MESSAGE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    char message[MAX_MESSAGE_LENGTH];
    int message_length;
} EncryptionContext;

void generate_key(EncryptionContext *ctx, int key_length) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    int charset_length = strlen(charset);

    memset(ctx->key, 0, sizeof(ctx->key));
    for (int i = 0; i < key_length; i++) {
        ctx->key[i] = charset[rand() % charset_length];
    }
    ctx->key_length = key_length;
}

void encrypt_message(EncryptionContext *ctx) {
    int i = 0, j = 0;
    while (i < ctx->message_length) {
        if (isalpha(ctx->message[i])) {
            ctx->message[i] = toupper(ctx->message[i]) + ctx->key[j++ % ctx->key_length];
        } else {
            ctx->message[i] = ctx->message[i];
        }
        i++;
    }
}

void decrypt_message(EncryptionContext *ctx) {
    int i = 0, j = 0;
    while (i < ctx->message_length) {
        if (isalpha(ctx->message[i])) {
            ctx->message[i] = (ctx->message[i] - ctx->key[j++ % ctx->key_length]) + 'A';
        } else {
            ctx->message[i] = ctx->message[i];
        }
        i++;
    }
}

int main() {
    EncryptionContext ctx;
    char message[MAX_MESSAGE_LENGTH];

    printf("Enter a message to encrypt: ");
    fgets(message, sizeof(message), stdin);
    ctx.message_length = strlen(message);
    strcpy(ctx.message, message);

    generate_key(&ctx, ctx.message_length);

    encrypt_message(&ctx);

    printf("Encrypted message: %s\n", ctx.message);

    decrypt_message(&ctx);

    printf("Decrypted message: %s\n", ctx.message);

    return 0;
}