//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 64
#define MAX_BLOCK_SIZE 64
#define ROUNDS 10

typedef struct {
    char key[MAX_KEY_SIZE];
    int key_size;
    char iv[MAX_BLOCK_SIZE];
    int iv_size;
    char *message;
    int message_size;
} encryption_context;

void generate_key(char *key, int key_size) {
    for (int i = 0; i < key_size; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[key_size] = '\0';
}

void generate_iv(char *iv, int iv_size) {
    for (int i = 0; i < iv_size; i++) {
        iv[i] = rand() % 26 + 'a';
    }
    iv[iv_size] = '\0';
}

void encryption(encryption_context *ctx) {
    char plaintext[MAX_BLOCK_SIZE];
    char ciphertext[MAX_BLOCK_SIZE];
    int plaintext_size = strlen(ctx->message);
    int ciphertext_size = plaintext_size + 1;
    strncpy(plaintext, ctx->message, plaintext_size);
    plaintext[plaintext_size] = '\0';
    
    for (int i = 0; i < plaintext_size; i++) {
        if (isalpha(plaintext[i])) {
            plaintext[i] = toupper(plaintext[i]);
        }
    }
    
    for (int i = 0; i < plaintext_size; i++) {
        ciphertext[i] = plaintext[i] ^ ctx->key[i % ctx->key_size];
    }
    
    strcat(ciphertext, ctx->iv);
    strcpy(ctx->message, ciphertext);
    ctx->message_size = ciphertext_size;
}

void decryption(encryption_context *ctx) {
    char plaintext[MAX_BLOCK_SIZE];
    char ciphertext[MAX_BLOCK_SIZE];
    int plaintext_size = strlen(ctx->message);
    int ciphertext_size = plaintext_size - ctx->iv_size;
    strncpy(ciphertext, ctx->message, ciphertext_size);
    ciphertext[ciphertext_size] = '\0';
    
    for (int i = 0; i < ciphertext_size; i++) {
        if (isalpha(ciphertext[i])) {
            ciphertext[i] = toupper(ciphertext[i]);
        }
    }
    
    for (int i = 0; i < ciphertext_size; i++) {
        plaintext[i] = ciphertext[i] ^ ctx->key[i % ctx->key_size];
    }
    
    strcpy(ctx->message, plaintext);
    ctx->message_size = plaintext_size;
}

int main() {
    encryption_context ctx;
    char *message = "Hello, world!";
    int message_size = strlen(message);
    
    generate_key(ctx.key, MAX_KEY_SIZE);
    generate_iv(ctx.iv, MAX_BLOCK_SIZE);
    
    ctx.message = malloc(message_size + MAX_BLOCK_SIZE);
    strcpy(ctx.message, message);
    ctx.message_size = message_size;
    
    encryption(&ctx);
    printf("Encrypted message: %s\n", ctx.message);
    
    decryption(&ctx);
    printf("Decrypted message: %s\n", ctx.message);
    
    free(ctx.message);
    return 0;
}