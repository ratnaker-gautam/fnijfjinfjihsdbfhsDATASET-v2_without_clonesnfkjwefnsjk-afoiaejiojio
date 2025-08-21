//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_KEY_SIZE 64
#define MAX_TEXT_SIZE 1024
#define ALPHABET_SIZE 26

typedef struct {
    char key[MAX_KEY_SIZE];
    int key_size;
    char text[MAX_TEXT_SIZE];
    int text_size;
    char alphabet[ALPHABET_SIZE];
} CipherContext;

void generate_alphabet(char* alphabet) {
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        alphabet[i] = 'a' + i;
    }
}

void generate_random_key(char* key, int key_size) {
    for (int i = 0; i < key_size; i++) {
        key[i] = 'a' + rand() % 26;
    }
}

void generate_random_text(char* text, int text_size) {
    for (int i = 0; i < text_size; i++) {
        text[i] = 'a' + rand() % 26;
    }
}

void encrypt(CipherContext* ctx) {
    for (int i = 0; i < ctx->text_size; i++) {
        ctx->text[i] = ctx->alphabet[(ctx->text[i] - 'a') + ctx->key[i % ctx->key_size] - 'a'] % 26 + 'a';
    }
}

void decrypt(CipherContext* ctx) {
    for (int i = 0; i < ctx->text_size; i++) {
        ctx->text[i] = ctx->alphabet[(ctx->text[i] - ctx->key[i % ctx->key_size]) - 'a' + 26] % 26 + 'a';
    }
}

int main() {
    srand(time(NULL));

    CipherContext ctx;
    generate_alphabet(ctx.alphabet);
    generate_random_key(ctx.key, ctx.key_size);
    generate_random_text(ctx.text, ctx.text_size);

    printf("Original text: %s\n", ctx.text);
    encrypt(&ctx);
    printf("Encrypted text: %s\n", ctx.text);
    decrypt(&ctx);
    printf("Decrypted text: %s\n", ctx.text);

    return 0;
}