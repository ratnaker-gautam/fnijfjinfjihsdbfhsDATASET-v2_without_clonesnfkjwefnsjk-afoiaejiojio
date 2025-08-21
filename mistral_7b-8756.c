//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256

void compress_rle(const unsigned char *input, size_t length, unsigned char *output) {
    size_t i = 0, j = 0;
    unsigned char prev_byte = input[0];
    unsigned char count = 1;

    while (i < length) {
        if (input[i] == prev_byte) {
            count++;
        } else {
            output[j++] = prev_byte;
            if (count > 1) {
                output[j++] = count;
            }
            prev_byte = input[i++];
            count = 1;
        }
    }

    // Add the last byte and count, if necessary
    output[j++] = prev_byte;
    if (count > 1) {
        output[j++] = count;
    }
}

size_t decompress_rle(const unsigned char *input, size_t length, unsigned char *output) {
    size_t i = 0, j = 0;

    while (i < length) {
        if (input[i] < 128) {
            output[j++] = input[i++];
        } else {
            output[j++] = input[i++];
            unsigned char count = input[i++];
            memcpy(output + j - count, output + j - 1, count);
        }
    }

    return j;
}

int main() {
    const unsigned char input[] = {0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x02, 0x02, 0x03};
    size_t input_length = sizeof(input) / sizeof(input[0]);

    unsigned char output_buffer[BUFFER_SIZE];
    size_t output_length;

    compress_rle(input, input_length, output_buffer);
    output_length = sizeof(output_buffer) / sizeof(output_buffer[0]);

    printf("Original size: %zu bytes\n", input_length);
    printf("Compressed size: %zu bytes\n", output_length);

    unsigned char output[input_length];
    decompress_rle(output_buffer, output_length, output);

    printf("Decompressed data:");
    for (size_t i = 0; i < input_length; ++i) {
        printf(" %02x", output[i]);
    }
    printf("\n");

    return 0;
}