//Falcon-180B DATASET v1.0 Category: Encryption ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_KEY_LENGTH 64
#define MAX_BLOCK_SIZE 32

typedef struct {
    unsigned char key[MAX_KEY_LENGTH];
    size_t key_length;
    unsigned char iv[MAX_BLOCK_SIZE];
} encryption_context;

void generate_random_key(unsigned char* key, size_t key_length) {
    for (int i = 0; i < key_length; i++) {
        key[i] = rand() % 256;
    }
}

void generate_random_iv(unsigned char* iv, size_t iv_length) {
    for (int i = 0; i < iv_length; i++) {
        iv[i] = rand() % 256;
    }
}

void xor_bytes(unsigned char* a, unsigned char* b, size_t length) {
    for (int i = 0; i < length; i++) {
        a[i] ^= b[i];
    }
}

void encrypt_block(unsigned char* input, size_t input_length, encryption_context* ctx) {
    size_t key_index = 0;
    for (int i = 0; i < input_length; i++) {
        input[i] ^= ctx->key[key_index];
        key_index = (key_index + 1) % ctx->key_length;
    }
}

void decrypt_block(unsigned char* input, size_t input_length, encryption_context* ctx) {
    encrypt_block(input, input_length, ctx);
}

int main() {
    encryption_context ctx;
    generate_random_key(ctx.key, MAX_KEY_LENGTH);
    generate_random_iv(ctx.iv, MAX_BLOCK_SIZE);
    unsigned char plaintext[MAX_BLOCK_SIZE];
    unsigned char ciphertext[MAX_BLOCK_SIZE];
    size_t plaintext_length = 0;
    size_t ciphertext_length = 0;
    printf("Enter plaintext: ");
    fgets(plaintext, sizeof(plaintext), stdin);
    plaintext_length = strlen(plaintext);
    printf("Plaintext length: %zu\n", plaintext_length);
    encrypt_block(plaintext, plaintext_length, &ctx);
    printf("Ciphertext: ");
    for (int i = 0; i < plaintext_length; i++) {
        printf("%02X ", plaintext[i]);
    }
    printf("\n");
    decrypt_block(plaintext, plaintext_length, &ctx);
    printf("Decrypted plaintext: %s\n", plaintext);
    return 0;
}