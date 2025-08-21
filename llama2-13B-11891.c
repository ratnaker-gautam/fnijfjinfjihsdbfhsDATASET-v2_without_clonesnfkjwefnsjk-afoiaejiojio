//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024
#define BUFFER_SIZE 64

typedef struct {
    char *data;
    size_t size;
} buffer_t;

void compression_init(buffer_t *buffer) {
    buffer->data = malloc(MAX_LENGTH);
    buffer->size = 0;
}

void compression_add(buffer_t *buffer, const char *data, size_t size) {
    size_t remaining = MAX_LENGTH - buffer->size;
    size_t copy_size = (remaining > size) ? size : remaining;

    memcpy(buffer->data + buffer->size, data, copy_size);
    buffer->size += copy_size;

    if (buffer->size == MAX_LENGTH) {
        compression_flush(buffer);
    }
}

void compression_flush(buffer_t *buffer) {
    size_t remaining = buffer->size;
    size_t copy_size = (remaining > BUFFER_SIZE) ? BUFFER_SIZE : remaining;

    char *output = malloc(copy_size);
    memcpy(output, buffer->data, copy_size);

    buffer->data = output;
    buffer->size = 0;
}

int main() {
    buffer_t buffer;

    compression_init(&buffer);

    char data[] = "Hello, world!";
    compression_add(&buffer, data, sizeof(data));
    compression_add(&buffer, "This is another string!", sizeof("This is another string!"));

    compression_flush(&buffer);

    char *compressed = buffer.data;
    size_t compressed_size = buffer.size;

    printf("Compressed string: %s\n", compressed);

    free(compressed);

    return 0;
}