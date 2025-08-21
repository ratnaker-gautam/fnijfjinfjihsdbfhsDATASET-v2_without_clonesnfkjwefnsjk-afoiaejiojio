//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BUFFER_SIZE 1024

typedef struct {
    unsigned char data[BUFFER_SIZE];
    size_t pos;
} compression_buffer;

void compress_rle(unsigned char *input, size_t length, compression_buffer *buffer) {
    size_t i = 0;
    bool repeat = false;

    buffer->pos = 0;

    while (i < length) {
        if (!repeat && i + 1 < length && input[i] == input[i + 1]) {
            // Repeat the same byte
            size_t count = 1;

            while (i + 1 < length && input[i] == input[i + 1]) {
                count++;
                i++;
            }

            buffer->data[buffer->pos++] = input[i]; // Store the byte
            buffer->data[buffer->pos++] = count; // Store the count
        } else {
            // Store the byte directly
            buffer->data[buffer->pos++] = input[i];
            repeat = false;
        }

        i++;
    }
}

size_t decompress_rle(const unsigned char *input, size_t length, unsigned char *output) {
    size_t i = 0, out_pos = 0;

    while (i < length) {
        if (length - i < 2) {
            return 0;
        }

        unsigned char byte = input[i++];
        size_t count = input[i++];

        while (count--) {
            output[out_pos++] = byte;
        }
    }

    return out_pos;
}

int main() {
    unsigned char input[] = {0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x02, 0x03, 0x03, 0x03};
    size_t input_length = sizeof(input) / sizeof(input[0]);

    compression_buffer buffer;

    compress_rle(input, input_length, &buffer);

    size_t output_length = decompress_rle(buffer.data, buffer.pos, input);

    if (output_length != input_length) {
        fprintf(stderr, "Decompression failed\n");
        return 1;
    }

    // Print the decompressed data
    for (size_t i = 0; i < output_length; i++) {
        printf("%02X ", input[i]);
    }
    printf("\n");

    return 0;
}