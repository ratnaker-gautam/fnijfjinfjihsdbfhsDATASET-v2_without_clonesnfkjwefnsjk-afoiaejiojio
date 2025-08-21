//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 64

typedef struct {
    char key[KEY_SIZE];
    char iv[BLOCK_SIZE];
} EncryptionContext;

void generate_key(char* key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

void generate_iv(char* iv) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        iv[i] = rand() % 26 + 'a';
    }
}

void encrypt_block(char* input, char* output, EncryptionContext* context) {
    char key_expanded[KEY_SIZE * BLOCK_SIZE];
    char iv_expanded[BLOCK_SIZE];

    for (int i = 0; i < BLOCK_SIZE; i++) {
        key_expanded[i] = context->key[i % KEY_SIZE];
        iv_expanded[i] = context->iv[i % KEY_SIZE];
    }

    for (int i = 0; i < BLOCK_SIZE; i++) {
        output[i] = input[i] ^ key_expanded[i];
    }
}

void decrypt_block(char* input, char* output, EncryptionContext* context) {
    char key_expanded[KEY_SIZE * BLOCK_SIZE];
    char iv_expanded[BLOCK_SIZE];

    for (int i = 0; i < BLOCK_SIZE; i++) {
        key_expanded[i] = context->key[i % KEY_SIZE];
        iv_expanded[i] = context->iv[i % KEY_SIZE];
    }

    for (int i = 0; i < BLOCK_SIZE; i++) {
        output[i] = input[i] ^ key_expanded[i];
    }
}

int main() {
    EncryptionContext context;
    generate_key(context.key);
    generate_iv(context.iv);

    FILE* input_file = fopen("input.txt", "rb");
    FILE* output_file = fopen("output.txt", "wb");

    char input_buffer[BLOCK_SIZE];
    char output_buffer[BLOCK_SIZE];

    while (fread(input_buffer, BLOCK_SIZE, 1, input_file) == 1) {
        encrypt_block(input_buffer, output_buffer, &context);
        fwrite(output_buffer, BLOCK_SIZE, 1, output_file);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}