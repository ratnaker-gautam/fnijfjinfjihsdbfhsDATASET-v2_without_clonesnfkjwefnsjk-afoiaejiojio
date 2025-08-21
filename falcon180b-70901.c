//Falcon-180B DATASET v1.0 Category: Encryption ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

typedef struct {
    char key[KEY_LENGTH];
    int key_index;
} EncryptionContext;

void init_encryption_context(EncryptionContext *ctx, char *key) {
    strcpy(ctx->key, key);
    ctx->key_index = 0;
}

void encrypt(char *message, EncryptionContext *ctx) {
    int i, j;
    for (i = 0; i < strlen(message); i += BLOCK_SIZE) {
        for (j = i; j < i + BLOCK_SIZE && j < strlen(message); j++) {
            char c = tolower(message[j]);
            if (isalpha(c)) {
                c = (c - 'a' + ctx->key[ctx->key_index]) % 26 + 'a';
            }
            message[j] = c;
        }
        ctx->key_index = (ctx->key_index + 1) % KEY_LENGTH;
    }
}

void decrypt(char *message, EncryptionContext *ctx) {
    int i, j;
    for (i = 0; i < strlen(message); i += BLOCK_SIZE) {
        for (j = i; j < i + BLOCK_SIZE && j < strlen(message); j++) {
            char c = tolower(message[j]);
            if (isalpha(c)) {
                c = (c - 'a' - ctx->key[ctx->key_index]) % 26 + 'a';
            }
            message[j] = c;
        }
        ctx->key_index = (ctx->key_index - 1 + KEY_LENGTH) % KEY_LENGTH;
    }
}

int main() {
    char message[1000];
    char key[KEY_LENGTH];
    EncryptionContext ctx;

    srand(time(NULL));
    strcpy(key, "Cyberpunk");

    printf("Enter message to encrypt: ");
    fgets(message, 1000, stdin);

    init_encryption_context(&ctx, key);
    encrypt(message, &ctx);

    printf("Encrypted message: %s\n", message);

    printf("Enter encrypted message to decrypt: ");
    fgets(message, 1000, stdin);

    decrypt(message, &ctx);

    printf("Decrypted message: %s\n", message);

    return 0;
}