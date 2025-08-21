//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 64
#define KEY_SIZE 16

typedef struct {
    unsigned char key[KEY_SIZE];
    unsigned char iv[BLOCK_SIZE];
} encryption_context;

void generate_key(unsigned char *key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void generate_iv(unsigned char *iv) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        iv[i] = rand() % 256;
    }
}

void encrypt_file(FILE *in_file, FILE *out_file, encryption_context *ctx) {
    unsigned char in_buffer[BLOCK_SIZE];
    unsigned char out_buffer[BLOCK_SIZE + 1];
    int bytes_read;

    while ((bytes_read = fread(in_buffer, 1, BLOCK_SIZE, in_file)) > 0) {
        memcpy(out_buffer, ctx->iv, BLOCK_SIZE);
        for (int i = 0; i < bytes_read; i++) {
            out_buffer[BLOCK_SIZE] = in_buffer[i] ^ ctx->key[i % KEY_SIZE];
            fwrite(out_buffer, 1, BLOCK_SIZE + 1, out_file);
        }
    }
}

void decrypt_file(FILE *in_file, FILE *out_file, encryption_context *ctx) {
    unsigned char in_buffer[BLOCK_SIZE + 1];
    unsigned char out_buffer[BLOCK_SIZE];
    int bytes_read;

    while ((bytes_read = fread(in_buffer, 1, BLOCK_SIZE + 1, in_file)) > 0) {
        memcpy(out_buffer, ctx->iv, BLOCK_SIZE);
        for (int i = 0; i < bytes_read; i++) {
            out_buffer[i] = in_buffer[i] ^ ctx->key[i % KEY_SIZE];
        }
        fwrite(out_buffer, 1, BLOCK_SIZE, out_file);
    }
}

int main() {
    FILE *in_file, *out_file;
    encryption_context ctx;

    generate_key(ctx.key);
    generate_iv(ctx.iv);

    in_file = fopen("input.txt", "rb");
    out_file = fopen("output.txt", "wb");

    encrypt_file(in_file, out_file, &ctx);

    fclose(in_file);
    fclose(out_file);

    return 0;
}