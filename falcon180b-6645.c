//Falcon-180B DATASET v1.0 Category: Encryption ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 256
#define MAX_MESSAGE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
} EncryptionContext;

void generate_key(EncryptionContext *ctx, const char *message) {
    int i, j;
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        ctx->key[i] = 0;
    }
    for (i = 0; i < strlen(message); i++) {
        ctx->key[i % MAX_KEY_LENGTH] ^= message[i];
    }
}

void encrypt(EncryptionContext *ctx, char *message) {
    int i, j;
    for (i = 0; i < strlen(message); i++) {
        message[i] ^= ctx->key[i % ctx->key_length];
    }
}

void decrypt(EncryptionContext *ctx, char *message) {
    int i, j;
    for (i = 0; i < strlen(message); i++) {
        message[i] ^= ctx->key[i % ctx->key_length];
    }
}

int main() {
    EncryptionContext ctx;
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
    int message_length;
    int key_length;

    printf("Enter the message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    message_length = strlen(message);

    printf("Enter the key: ");
    fgets(key, MAX_KEY_LENGTH, stdin);
    key_length = strlen(key);

    generate_key(&ctx, key);

    encrypt(&ctx, message);

    printf("Encrypted message: %s\n", message);

    decrypt(&ctx, message);

    printf("Decrypted message: %s\n", message);

    return 0;
}