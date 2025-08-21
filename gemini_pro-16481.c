//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char *data;
    size_t size;
} compressed_buffer;

static compressed_buffer *compress(const unsigned char *input, size_t input_size) {
    compressed_buffer *output = malloc(sizeof(compressed_buffer));
    if (!output) {
        return NULL;
    }

    output->data = malloc(input_size);
    if (!output->data) {
        free(output);
        return NULL;
    }

    output->size = input_size;
    memcpy(output->data, input, input_size);

    return output;
}

static void decompress(const compressed_buffer *input, unsigned char *output, size_t output_size) {
    if (input->size > output_size) {
        return;
    }

    memcpy(output, input->data, input->size);
}

static void print_buffer(const char *name, const unsigned char *data, size_t size) {
    printf("%s (%lu bytes): ", name, size);
    for (size_t i = 0; i < size; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}

int main(void) {
    const char *input = "Hello, world!";
    size_t input_size = strlen(input);

    unsigned char output[1024];
    size_t output_size = sizeof(output);

    compressed_buffer *compressed = compress((const unsigned char *)input, input_size);
    if (!compressed) {
        return 1;
    }

    print_buffer("Input", (const unsigned char *)input, input_size);
    print_buffer("Compressed", compressed->data, compressed->size);

    decompress(compressed, output, output_size);
    free(compressed->data);
    free(compressed);

    print_buffer("Decompressed", output, output_size);

    return 0;
}