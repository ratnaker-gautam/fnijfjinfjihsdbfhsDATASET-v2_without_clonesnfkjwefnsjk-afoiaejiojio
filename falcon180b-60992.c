//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_KEY_SIZE 1024
#define MAX_MESSAGE_SIZE 4096

typedef struct {
    char key[MAX_KEY_SIZE];
    char message[MAX_MESSAGE_SIZE];
    char encrypted_message[MAX_MESSAGE_SIZE];
} EncryptionContext;

void generate_random_key(EncryptionContext* ctx) {
    srand(time(NULL));
    for (int i = 0; i < strlen(ctx->key); i++) {
        ctx->key[i] = rand() % 26 + 'A';
    }
}

void encrypt_message(EncryptionContext* ctx) {
    for (int i = 0; i < strlen(ctx->message); i++) {
        if (isalpha(ctx->message[i])) {
            ctx->encrypted_message[i] = (ctx->message[i] + ctx->key[i % strlen(ctx->key)] - 'A' + 26) % 26 + 'A';
        } else {
            ctx->encrypted_message[i] = ctx->message[i];
        }
    }
}

void decrypt_message(EncryptionContext* ctx) {
    for (int i = 0; i < strlen(ctx->encrypted_message); i++) {
        if (isalpha(ctx->encrypted_message[i])) {
            ctx->message[i] = (ctx->encrypted_message[i] - ctx->key[i % strlen(ctx->key)] + 'A' - 1) % 26 + 'A';
        } else {
            ctx->message[i] = ctx->encrypted_message[i];
        }
    }
}

int main() {
    EncryptionContext ctx;
    ctx.key[0] = '\0';
    ctx.message[0] = '\0';
    ctx.encrypted_message[0] = '\0';

    printf("Enter the message to be encrypted: ");
    fgets(ctx.message, MAX_MESSAGE_SIZE, stdin);

    printf("Enter the encryption key: ");
    fgets(ctx.key, MAX_KEY_SIZE, stdin);

    generate_random_key(&ctx);
    encrypt_message(&ctx);
    printf("Encrypted message: %s\n", ctx.encrypted_message);

    decrypt_message(&ctx);
    printf("Decrypted message: %s\n", ctx.message);

    return 0;
}