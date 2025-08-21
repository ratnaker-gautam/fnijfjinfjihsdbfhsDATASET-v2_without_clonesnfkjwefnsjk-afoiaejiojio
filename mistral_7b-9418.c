//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 1024

typedef struct {
    unsigned char data[BUFFER_SIZE];
    size_t length;
    size_t position;
} compress_buffer;

void compress_rle(unsigned char *input, size_t size, compress_buffer *output) {
    size_t i = 0;
    size_t repeat = 1;

    output->position = 0;

    while (i < size) {
        if (i + repeat < size && input[i] == input[i + repeat]) {
            repeat++;
        } else {
            if (repeat > 1) {
                output->data[output->position++] = input[i];
                output->data[output->position++] = (unsigned char)repeat;
            } else {
                output->data[output->position++] = input[i];
            }
            repeat = 1;
        }
        i++;
    }

    output->length = output->position;
}

void decompress_rle(unsigned char *input, size_t size, unsigned char *output) {
    size_t i = 0;
    size_t repeat;

    while (i < size) {
        repeat = input[i++];
        if (repeat > 0) {
            memcpy(output, input + i - repeat, repeat);
            i += repeat;
        }
    }
}

int main() {
    unsigned char input[] = {0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01};
    compress_buffer output;

    compress_rle(input, sizeof(input), &output);

    size_t output_size = sizeof(output);

    unsigned char decompressed[sizeof(input)];

    decompress_rle(output.data, output.length, decompressed);

    int result = memcmp(input, decompressed, sizeof(input));

    if (result == 0) {
        printf("Compression and decompression were successful.\n");
    } else {
        printf("Compression and decompression failed.\n");
    }

    free(output.data);

    return 0;
}