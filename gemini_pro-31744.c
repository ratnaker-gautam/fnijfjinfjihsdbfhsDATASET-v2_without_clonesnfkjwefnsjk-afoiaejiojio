//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

typedef struct {
    uint8_t *data;
    size_t size;
} buffer;

buffer *buffer_new(size_t size) {
    buffer *buf = malloc(sizeof(buffer));
    buf->data = malloc(size);
    buf->size = size;
    return buf;
}

void buffer_free(buffer *buf) {
    free(buf->data);
    free(buf);
}

void buffer_append(buffer *buf, const void *data, size_t size) {
    if (buf->size < buf->size + size) {
        buf->data = realloc(buf->data, buf->size + size);
        buf->size += size;
    }
    memcpy(buf->data + buf->size - size, data, size);
}

uint8_t *compress(const uint8_t *data, size_t size, size_t *out_size) {
    buffer *buf = buffer_new(size);

    uint8_t prev = 0;
    uint8_t count = 0;
    for (size_t i = 0; i < size; i++) {
        uint8_t c = data[i];
        if (c == prev) {
            count++;
        } else {
            buffer_append(buf, &prev, 1);
            buffer_append(buf, &count, 1);
            prev = c;
            count = 1;
        }
    }
    buffer_append(buf, &prev, 1);
    buffer_append(buf, &count, 1);

    *out_size = buf->size;
    return buf->data;
}

uint8_t *decompress(const uint8_t *data, size_t size, size_t *out_size) {
    buffer *buf = buffer_new(size);

    for (size_t i = 0; i < size;) {
        uint8_t c = data[i++];
        uint8_t count = data[i++];
        for (size_t j = 0; j < count; j++) {
            buffer_append(buf, &c, 1);
        }
    }

    *out_size = buf->size;
    return buf->data;
}

int main() {
    const char *text = "Hello, world!";
    size_t text_size = strlen(text);
    printf("Text: %s\n", text);

    size_t compressed_size;
    uint8_t *compressed = compress((const uint8_t *)text, text_size, &compressed_size);
    printf("Compressed: (%ld bytes)\n", compressed_size);

    size_t decompressed_size;
    uint8_t *decompressed = decompress(compressed, compressed_size, &decompressed_size);
    printf("Decompressed: (%ld bytes)\n", decompressed_size);
    printf("Output: %s\n", decompressed);

    free(compressed);
    free(decompressed);
    return 0;
}