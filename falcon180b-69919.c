//Falcon-180B DATASET v1.0 Category: Encryption ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
} EncryptionContext;

void generate_key(EncryptionContext* ctx) {
    int i;
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        ctx->key[i] = rand() % 26 + 'a';
    }
    ctx->key[MAX_KEY_LENGTH - 1] = '\0';
}

void encrypt_message(EncryptionContext* ctx) {
    int i, j;
    for (i = 0, j = 0; j < strlen(ctx->message); i++, j++) {
        if (isalpha(ctx->message[j])) {
            ctx->message[i] = (((ctx->message[j] - 'a' + ctx->key[i % MAX_KEY_LENGTH] - 'a') % 26) + 'a');
        } else {
            ctx->message[i] = ctx->message[j];
        }
    }
    ctx->message[i] = '\0';
}

void decrypt_message(EncryptionContext* ctx) {
    int i, j;
    for (i = 0, j = 0; j < strlen(ctx->message); i++, j++) {
        if (isalpha(ctx->message[j])) {
            ctx->message[i] = (((ctx->message[j] - 'a' - ctx->key[i % MAX_KEY_LENGTH] - 'a' + 26) % 26) + 'a');
        } else {
            ctx->message[i] = ctx->message[j];
        }
    }
    ctx->message[i] = '\0';
}

int main() {
    EncryptionContext ctx;
    char message[MAX_MESSAGE_LENGTH] = "Hello, World!";
    generate_key(&ctx);
    encrypt_message(&ctx);
    printf("Encrypted message: %s\n", ctx.message);
    decrypt_message(&ctx);
    printf("Decrypted message: %s\n", ctx.message);
    return 0;
}