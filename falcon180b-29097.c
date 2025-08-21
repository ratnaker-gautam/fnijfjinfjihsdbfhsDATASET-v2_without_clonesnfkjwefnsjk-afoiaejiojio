//Falcon-180B DATASET v1.0 Category: Encryption ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 128
#define MAX_MESSAGE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    char message[MAX_MESSAGE_LENGTH];
    int message_length;
    char encrypted_message[MAX_MESSAGE_LENGTH];
    int encrypted_message_length;
} EncryptionContext;

void generate_key(EncryptionContext* ctx) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    ctx->key_length = rand() % MAX_KEY_LENGTH + 1;
    ctx->message_length = 0;
    for (int i = 0; i < ctx->key_length; i++) {
        ctx->key[i] = charset[rand() % strlen(charset)];
    }
}

void encrypt_message(EncryptionContext* ctx) {
    ctx->message_length = strlen(ctx->message);
    ctx->encrypted_message_length = ctx->message_length + 1;
    ctx->encrypted_message[ctx->encrypted_message_length - 1] = '\0';

    for (int i = 0; i < ctx->message_length; i++) {
        ctx->encrypted_message[i] = ctx->message[i] ^ ctx->key[i % ctx->key_length];
    }
}

void decrypt_message(EncryptionContext* ctx) {
    ctx->message_length = strlen(ctx->encrypted_message);
    ctx->encrypted_message_length = ctx->message_length + 1;
    ctx->encrypted_message[ctx->encrypted_message_length - 1] = '\0';

    for (int i = 0; i < ctx->message_length; i++) {
        ctx->message[i] = ctx->encrypted_message[i] ^ ctx->key[i % ctx->key_length];
    }
}

int main() {
    EncryptionContext ctx;
    generate_key(&ctx);
    printf("Key: %s\n", ctx.key);
    printf("Message: ");
    scanf("%s", ctx.message);
    encrypt_message(&ctx);
    printf("Encrypted Message: %s\n", ctx.encrypted_message);
    decrypt_message(&ctx);
    printf("Decrypted Message: %s\n", ctx.message);
    return 0;
}