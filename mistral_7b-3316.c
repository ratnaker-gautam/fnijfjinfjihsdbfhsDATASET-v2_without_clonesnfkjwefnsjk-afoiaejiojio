//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define PAD_SIZE 256

typedef struct {
    char message[1024];
    char pad[PAD_SIZE][PAD_SIZE];
    int pad_index;
} Shannon_Context;

void generate_pad(Shannon_Context *ctx) {
    for (int i = 0; i < PAD_SIZE; ++i) {
        for (int j = 0; j < PAD_SIZE; ++j) {
            ctx->pad[i][j] = (char)(rand() % 128);
        }
    }
}

void encode(Shannon_Context *ctx, const char *input) {
    int len = strlen(input);

    for (int i = 0; i < len; ++i) {
        ctx->pad_index = (ctx->pad_index + input[i] + ctx->pad[i % PAD_SIZE][i % PAD_SIZE]) % PAD_SIZE;
        ctx->message[i] = ctx->pad[i % PAD_SIZE][ctx->pad_index];
    }
}

void decode(Shannon_Context *ctx, const char *encoded) {
    int len = strlen(encoded);

    for (int i = 0; i < len; ++i) {
        ctx->pad_index = (ctx->pad_index - encoded[i] + PAD_SIZE) % PAD_SIZE;
        ctx->pad[i % PAD_SIZE][ctx->pad_index] = ctx->message[i];
    }
}

void print_message(const Shannon_Context *ctx) {
    printf("Encoded message: %s\n", ctx->message);
}

int main() {
    Shannon_Context ctx = { 0 };
    generate_pad(&ctx);

    const char *message = "Hello, World!";
    const int message_len = strlen(message);

    encode(&ctx, message);

    printf("Encoded message:\n");
    print_message(&ctx);

    const char *encoded = ctx.message;

    decode(&ctx, encoded);

    printf("\nDecoded message:\n");
    print_message(&ctx);

    return 0;
}