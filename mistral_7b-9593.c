//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

#define BUF_SIZE 1024

typedef struct {
    unsigned char data[BUF_SIZE];
    size_t pos;
} buffer;

void rle_compress(unsigned char *input, size_t length, unsigned char *output) {
    size_t i = 0;
    unsigned char current = input[0];
    size_t count = 1;
    buffer out_buf;
    out_buf.pos = 0;

    while (i < length) {
        if (input[i] == current) {
            count++;
        } else {
            if (count > 1) {
                out_buf.data[out_buf.pos++] = current;
                out_buf.data[out_buf.pos++] = count;
            } else {
                out_buf.data[out_buf.pos++] = current;
            }
            current = input[i];
            count = 1;
        }
        i++;
    }

    if (count > 1) {
        out_buf.data[out_buf.pos++] = current;
        out_buf.data[out_buf.pos++] = count;
    }

    size_t out_length = out_buf.pos;

    for (size_t j = 0; j < out_length; j++) {
        output[j] = out_buf.data[j];
    }
}

int main() {
    unsigned char input[] = {0x00, 0x01, 0x00, 0x01, 0x01, 0x01, 0x00, 0x01, 0x01, 0x01, 0x00, 0x01, 0x01, 0x01};
    size_t input_length = sizeof(input) / sizeof(input[0]);
    unsigned char output[BUF_SIZE];
    size_t output_length;

    rle_compress(input, input_length, output);
    output_length = sizeof(output) / sizeof(output[0]);

    printf("Input length: %zu\n", input_length);
    printf("Output length: %zu\n", output_length);

    for (size_t i = 0; i < output_length; i++) {
        printf("%02x ", output[i]);
    }
    printf("\n");

    return 0;
}