//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024
#define MAX_OUTPUT_SIZE 1024

typedef struct {
    unsigned char *input;
    unsigned char *output;
    unsigned long input_size;
    unsigned long output_size;
} compression_context;

void compress(compression_context *context) {
    unsigned long input_index = 0;
    unsigned long output_index = 0;
    unsigned char current_byte = context->input[input_index];
    unsigned char previous_byte = 0;
    unsigned char count = 0;

    while (input_index < context->input_size) {
        if (current_byte == previous_byte) {
            count++;
        } else {
            if (count > 0) {
                context->output[output_index++] = previous_byte;
                context->output[output_index++] = count;
            }
            previous_byte = current_byte;
            count = 1;
        }
        current_byte = context->input[++input_index];
    }

    if (count > 0) {
        context->output[output_index++] = previous_byte;
        context->output[output_index++] = count;
    }

    context->output_size = output_index;
}

void decompress(compression_context *context) {
    unsigned long input_index = 0;
    unsigned long output_index = 0;
    unsigned char current_byte = context->input[input_index];
    unsigned char count = context->input[++input_index];

    while (input_index < context->input_size) {
        while (count > 0) {
            context->output[output_index++] = current_byte;
            count--;
        }
        current_byte = context->input[++input_index];
        count = context->input[++input_index];
    }

    context->output_size = output_index;
}

int main() {
    compression_context context;
    unsigned char input[MAX_INPUT_SIZE];
    unsigned char output[MAX_OUTPUT_SIZE];

    // Read input from stdin
    context.input_size = fread(input, 1, MAX_INPUT_SIZE, stdin);

    // Compress input
    context.input = input;
    context.output = output;
    compress(&context);

    // Write compressed output to stdout
    fwrite(output, 1, context.output_size, stdout);

    // Decompress compressed output
    context.input = output;
    context.output = input;
    decompress(&context);

    // Write decompressed output to stdout
    fwrite(input, 1, context.output_size, stdout);

    return 0;
}