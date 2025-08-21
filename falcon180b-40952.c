//Falcon-180B DATASET v1.0 Category: Encryption ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 16
#define MAX_MESSAGE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    int mode;
} encryption_context;

void set_key(encryption_context* ctx, const char* key) {
    strncpy(ctx->key, key, MAX_KEY_LENGTH);
    ctx->key_length = strlen(key);
}

void set_mode(encryption_context* ctx, int mode) {
    ctx->mode = mode;
}

void encrypt(encryption_context* ctx, char* message) {
    int i, j, k;
    for (i = 0, j = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            k = tolower(message[i]) - 'a';
            if (ctx->mode == 0) {
                k = (k + ctx->key_length) % 26;
            } else {
                k = (k - ctx->key_length + 26) % 26;
            }
            message[j++] = k + 'a';
        } else {
            message[j++] = message[i];
        }
    }
    message[j] = '\0';
}

void decrypt(encryption_context* ctx, char* message) {
    int i, j, k;
    for (i = 0, j = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            k = tolower(message[i]) - 'a';
            if (ctx->mode == 0) {
                k = (k - ctx->key_length + 26) % 26;
            } else {
                k = (k + ctx->key_length) % 26;
            }
            message[j++] = k + 'a';
        } else {
            message[j++] = message[i];
        }
    }
    message[j] = '\0';
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    printf("Enter a message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    encryption_context ctx;
    set_key(&ctx, "secret");
    set_mode(&ctx, 0);
    encrypt(&ctx, message);
    printf("Encrypted message: %s\n", message);
    decrypt(&ctx, message);
    printf("Decrypted message: %s\n", message);
    return 0;
}