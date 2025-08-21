//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

typedef struct {
    FILE *in;
    FILE *out;
    char key[KEY_LENGTH];
} Context;

void generate_key(char *key) {
    time_t now = time(NULL);
    srand(now);
    for (int i = 0; i < KEY_LENGTH; ++i) {
        key[i] = rand() % 256;
    }
}

int encrypt_block(Context *ctx, char *buffer, int len) {
    char key_index = 0;
    for (int i = 0; i < len; ++i) {
        buffer[i] ^= ctx->key[key_index];
        ++key_index;
        if (key_index == KEY_LENGTH) {
            key_index = 0;
        }
    }
    return fwrite(buffer, 1, len, ctx->out) == len;
}

int decrypt_block(Context *ctx, char *buffer, int len) {
    char key_index = 0;
    for (int i = 0; i < len; ++i) {
        buffer[i] ^= ctx->key[key_index];
        ++key_index;
        if (key_index == KEY_LENGTH) {
            key_index = 0;
        }
    }
    return fwrite(buffer, 1, len, ctx->out) == len;
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *in = fopen(argv[1], "rb");
    if (!in) {
        printf("Error opening input file.\n");
        return 1;
    }

    FILE *out = fopen(argv[2], "wb");
    if (!out) {
        printf("Error opening output file.\n");
        fclose(in);
        return 1;
    }

    Context ctx;
    ctx.in = in;
    ctx.out = out;
    generate_key(ctx.key);

    char buffer[BLOCK_SIZE];
    int len;
    while ((len = fread(buffer, 1, BLOCK_SIZE, in)) > 0) {
        if (!encrypt_block(&ctx, buffer, len)) {
            printf("Error writing to output file.\n");
            fclose(in);
            fclose(out);
            return 1;
        }
    }

    fclose(in);
    fclose(out);

    return 0;
}