//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024
#define MAX_OUTPUT_SIZE 4096
#define BLOCK_SIZE 128

typedef struct {
    unsigned char data[BLOCK_SIZE];
    unsigned char compressed_data[BLOCK_SIZE];
    int index;
    int run_length;
    int last_value;
} CompressionContext;

void compress(CompressionContext *context) {
    int i;

    context->index = 0;
    context->run_length = 0;
    context->last_value = context->data[context->index];

    for (i = 0; i < BLOCK_SIZE; ++i) {
        if (i < BLOCK_SIZE - 1 && context->data[i] == context->data[i + 1]) {
            ++context->run_length;
        } else {
            if (context->run_length > 1) {
                context->compressed_data[context->index++] = (unsigned char)(context->run_length >> 1);
                context->compressed_data[context->index++] = context->last_value;
                context->run_length = 0;
            }
            context->last_value = context->data[i];
        }
    }

    if (context->run_length > 0) {
        context->compressed_data[context->index++] = (unsigned char)(context->run_length >> 1);
        context->compressed_data[context->index++] = context->last_value;
    }
}

int main(int argc, char *argv[]) {
    unsigned char input_data[MAX_INPUT_SIZE];
    unsigned char output_data[MAX_OUTPUT_SIZE];
    CompressionContext context;
    int input_size, output_size;

    if (argc != 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "rb");
    if (!input_file) {
        perror("Error opening input file");
        return 1;
    }

    fread(input_data, 1, MAX_INPUT_SIZE, input_file);
    fclose(input_file);

    input_size = (int)fread(input_data, 1, MAX_INPUT_SIZE, stdin);

    if (input_size > MAX_INPUT_SIZE) {
        fprintf(stderr, "Input data size exceeds maximum allowed\n");
        return 1;
    }

    memset(&context, 0, sizeof(context));
    compress(&context);

    output_size = (sizeof(context.compressed_data) + context.index) & ~(sizeof(unsigned char) - 1);

    memcpy(output_data, context.compressed_data, context.index);

    printf("Compressed data size: %d bytes\n", output_size);

    FILE *output_file = fopen("output.bin", "wb");
    if (!output_file) {
        perror("Error opening output file");
        return 1;
    }

    fwrite(output_data, 1, output_size, output_file);
    fclose(output_file);

    return 0;
}