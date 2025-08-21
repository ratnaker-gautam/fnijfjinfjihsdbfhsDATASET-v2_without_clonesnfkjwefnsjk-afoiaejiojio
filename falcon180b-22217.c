//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_KEY_LENGTH 256
#define MAX_BLOCK_SIZE 64

typedef struct {
    unsigned char key[MAX_KEY_LENGTH];
    int key_length;
    unsigned char iv[MAX_BLOCK_SIZE];
} cipher_context;

void generate_random_key(unsigned char* key, int length) {
    for (int i = 0; i < length; i++) {
        key[i] = rand() % 256;
    }
}

void generate_random_iv(unsigned char* iv, int length) {
    for (int i = 0; i < length; i++) {
        iv[i] = rand() % 256;
    }
}

void encrypt_block(unsigned char* input, unsigned char* output, cipher_context* context) {
    unsigned char key_stream[MAX_BLOCK_SIZE];
    int key_index = 0;
    int i;

    for (i = 0; i < context->key_length; i++) {
        key_stream[i] = context->key[i];
    }

    for (; i < MAX_BLOCK_SIZE; i++) {
        key_stream[i] = key_stream[i - context->key_length];
    }

    for (i = 0; i < context->key_length; i++) {
        output[i] = input[i] ^ key_stream[i];
    }

    for (; i < MAX_BLOCK_SIZE; i++) {
        output[i] = input[i] ^ key_stream[i - context->key_length];
    }
}

void decrypt_block(unsigned char* input, unsigned char* output, cipher_context* context) {
    encrypt_block(input, output, context);
}

int main() {
    cipher_context context;

    generate_random_key(context.key, MAX_KEY_LENGTH);
    generate_random_iv(context.iv, MAX_BLOCK_SIZE);

    unsigned char input[MAX_BLOCK_SIZE];
    unsigned char output[MAX_BLOCK_SIZE];

    printf("Enter plaintext: ");
    fgets(input, MAX_BLOCK_SIZE, stdin);

    encrypt_block(input, output, &context);

    printf("Ciphertext: ");
    for (int i = 0; i < MAX_BLOCK_SIZE; i++) {
        printf("%02X", output[i]);
    }

    decrypt_block(output, input, &context);

    printf("\nPlaintext: %s", input);

    return 0;
}