//Falcon-180B DATASET v1.0 Category: Encryption ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000
#define MAX_ENCRYPTED_LENGTH (MAX_MESSAGE_LENGTH * 2)

typedef struct {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    char encrypted[MAX_ENCRYPTED_LENGTH];
} EncryptionContext;

void generate_key(EncryptionContext *ctx) {
    int i;
    for (i = 0; i < strlen(ctx->message); i++) {
        ctx->key[i] = ctx->message[i];
    }
}

void encrypt(EncryptionContext *ctx) {
    int i, j;
    for (i = 0, j = 0; i < strlen(ctx->message); i++) {
        if (isalpha(ctx->message[i])) {
            if (isupper(ctx->message[i])) {
                ctx->encrypted[j] = ctx->key[i];
            } else {
                ctx->encrypted[j] = ctx->key[i] + 32;
            }
            j++;
        } else {
            ctx->encrypted[j] = ctx->message[i];
            j++;
        }
    }
    ctx->encrypted[j] = '\0';
}

int main() {
    EncryptionContext ctx;
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
    char encrypted[MAX_ENCRYPTED_LENGTH];

    printf("Enter a message to be encrypted: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    message[strcspn(message, "\n")] = '\0';

    printf("Enter a key to be used for encryption: ");
    fgets(key, MAX_KEY_LENGTH, stdin);
    key[strcspn(key, "\n")] = '\0';

    strcpy(ctx.message, message);
    strcpy(ctx.key, key);

    generate_key(&ctx);
    encrypt(&ctx);

    printf("Encrypted message: %s\n", ctx.encrypted);

    return 0;
}