//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdint.h>

#define MAX_LEN 1024
#define BITS_PER_BYTE 8

struct byte_stream {
    uint8_t *data;
    size_t len;
};

void init_byte_stream(struct byte_stream *stream, const uint8_t *data, size_t len) {
    stream->data = data;
    stream->len = len;
}

void compress_byte_stream(struct byte_stream *stream) {
    size_t i, j, k;
    uint8_t prev = 0;
    uint8_t curr = 0;
    uint8_t next = 0;
    uint8_t delta = 0;
    uint8_t out = 0;

    for (i = 0; i < stream->len; i++) {
        curr = stream->data[i];
        if (prev == 0) {
            prev = curr;
            next = curr;
            delta = 0;
        } else {
            delta = curr - prev;
            out = (prev << BITS_PER_BYTE) | (delta & 0xFF);
            prev = curr;
            next = delta >> BITS_PER_BYTE;
        }
        stream->data[i] = out;
    }
}

void decompress_byte_stream(struct byte_stream *stream) {
    size_t i, j, k;
    uint8_t prev = 0;
    uint8_t curr = 0;
    uint8_t next = 0;
    uint8_t delta = 0;
    uint8_t out = 0;

    for (i = 0; i < stream->len; i++) {
        curr = stream->data[i];
        if (prev == 0) {
            prev = curr;
            next = curr;
            delta = 0;
        } else {
            delta = (curr & 0xFF) - (prev << BITS_PER_BYTE);
            out = (prev << BITS_PER_BYTE) | (delta & 0xFF);
            prev = curr;
            next = delta >> BITS_PER_BYTE;
        }
        stream->data[i] = out;
    }
}

int main() {
    uint8_t data[] = "Hello, world!";
    size_t len = sizeof(data) / sizeof(data[0]);
    struct byte_stream stream;

    init_byte_stream(&stream, data, len);
    compress_byte_stream(&stream);
    printf("Compressed data: ");
    for (size_t i = 0; i < stream.len; i++) {
        printf("%02x", stream.data[i]);
    }
    printf("\n");

    decompress_byte_stream(&stream);
    printf("Original data: ");
    for (size_t i = 0; i < len; i++) {
        printf("%c", data[i]);
    }
    printf("\n");

    return 0;
}