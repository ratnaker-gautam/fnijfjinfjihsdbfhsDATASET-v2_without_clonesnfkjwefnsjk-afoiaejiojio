//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: Claude Shannon
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#define RLE_BUFFER_SIZE (1024 * 16)

typedef struct {
    uint8_t buffer[RLE_BUFFER_SIZE];
    size_t write_ptr;
    size_t read_ptr;
} RLEBuffer;

void rle_encode(RLEBuffer *buffer, uint8_t value) {
    if (buffer->write_ptr >= RLE_BUFFER_SIZE) {
        fprintf(stderr, "Buffer overflow\n");
        return;
    }

    if (buffer->write_ptr > 0 && buffer->buffer[buffer->write_ptr - 1] == value) {
        buffer->buffer[buffer->write_ptr]++;
    } else {
        buffer->buffer[buffer->write_ptr++] = value;
    }
}

size_t rle_decode(const RLEBuffer *buffer, uint8_t *output, size_t size) {
    size_t read_ptr = 0;
    size_t written = 0;

    while (read_ptr < buffer->write_ptr && written < size) {
        if (buffer->buffer[read_ptr] < 128) {
            output[written++] = buffer->buffer[read_ptr++];
        } else {
            output[written++] = buffer->buffer[read_ptr++];
            output[written++] = buffer->buffer[read_ptr++];
            read_ptr++;
        }
    }

    return written;
}

void rle_buffer_init(RLEBuffer *buffer) {
    buffer->write_ptr = 0;
    buffer->read_ptr = 0;
}

int main() {
    RLEBuffer buffer;
    uint8_t input[1024] = { 0 };
    uint8_t output[1024] = { 0 };

    rle_buffer_init(&buffer);

    for (size_t i = 0; i < 1024; i++) {
        rle_encode(&buffer, input[i]);
    }

    size_t bytes_written = rle_decode(&buffer, output, sizeof(output));

    for (size_t i = 0; i < bytes_written; i++) {
        if (input[i] != output[i]) {
            fprintf(stderr, "Decoding failed\n");
            return 1;
        }
    }

    printf("Decoding successful\n");

    return 0;
}