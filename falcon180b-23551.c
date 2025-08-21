//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 64

typedef struct {
    char key[KEY_LENGTH];
    int key_index;
} encryption_context;

void generate_key(encryption_context *ctx) {
    char key[KEY_LENGTH];
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+~`|}{[]:;?><,./-=";
    int i = 0;

    for (i = 0; i < KEY_LENGTH; i++) {
        ctx->key[i] = charset[rand() % strlen(charset)];
    }

    ctx->key_index = 0;
}

void encrypt(encryption_context *ctx, char *plaintext, char *ciphertext) {
    int i, j;

    for (i = 0, j = 0; i < strlen(plaintext); i++) {
        if (isalpha(plaintext[i])) {
            ciphertext[j++] = ctx->key[ctx->key_index % KEY_LENGTH] ^ plaintext[i];
            ctx->key_index++;
        } else {
            ciphertext[j++] = plaintext[i];
        }
    }

    ciphertext[j] = '\0';
}

void decrypt(encryption_context *ctx, char *ciphertext, char *plaintext) {
    int i, j;

    for (i = 0, j = 0; i < strlen(ciphertext); i++) {
        if (isalpha(ciphertext[i])) {
            plaintext[j++] = ctx->key[ctx->key_index % KEY_LENGTH] ^ ciphertext[i];
            ctx->key_index++;
        } else {
            plaintext[j++] = ciphertext[i];
        }
    }

    plaintext[j] = '\0';
}

int main() {
    encryption_context ctx;
    char plaintext[BLOCK_SIZE];
    char ciphertext[BLOCK_SIZE];

    generate_key(&ctx);
    printf("Key: %s\n", ctx.key);

    printf("Enter plaintext: ");
    fgets(plaintext, BLOCK_SIZE, stdin);

    encrypt(&ctx, plaintext, ciphertext);
    printf("Ciphertext: %s\n", ciphertext);

    decrypt(&ctx, ciphertext, plaintext);
    printf("Decrypted plaintext: %s\n", plaintext);

    return 0;
}