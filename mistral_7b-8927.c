//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define BUFFER_SIZE 256

typedef struct {
    uint8_t data[BUFFER_SIZE];
    size_t  pos;
} compression_buffer;

void compress(const uint8_t* input, size_t length, uint8_t* output) {
    compression_buffer cb;
    memset(&cb, 0, sizeof(cb));

    uint8_t last_byte = input[0];
    size_t count = 1;

    for (size_t i = 0; i < length; ++i) {
        if (input[i] == last_byte) {
            ++count;
        } else {
            if (count > 1) {
                cb.data[cb.pos++] = count;
                cb.data[cb.pos++] = last_byte;
            } else {
                cb.data[cb.pos++] = last_byte;
            }

            last_byte = input[i];
            count = 1;
        }
    }

    if (count > 1) {
        cb.data[cb.pos++] = count;
        cb.data[cb.pos++] = last_byte;
    }

    size_t output_size = cb.pos;
    memcpy(output, cb.data, output_size);
}

int main() {
    const uint8_t input[] = {0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x02, 0x02, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05};
    size_t input_length = sizeof(input) / sizeof(input[0]);

    uint8_t output[BUFFER_SIZE];
    size_t output_size = BUFFER_SIZE;

    compress(input, input_length, output);

    printf("Input size: %zu bytes\n", input_length);
    printf("Output size: %zu bytes\n", (size_t)(output_size - (output_size % BUFFER_SIZE)));

    for (size_t i = 0; i < output_size; ++i) {
        printf("%02X ", output[i]);
    }
    printf("\n");

    return 0;
}