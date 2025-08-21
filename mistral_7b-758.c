//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 1024

typedef struct {
    char buffer[BUFFER_SIZE];
    size_t pos;
} CircularBuffer;

void init_circular_buffer(CircularBuffer *cb) {
    cb->pos = 0;
}

int write_circular_buffer(CircularBuffer *cb, const char *data, size_t size) {
    size_t space_left = BUFFER_SIZE - cb->pos;

    if (size > space_left) {
        return -1;
    }

    memcpy(cb->buffer + cb->pos, data, size);
    cb->pos += size;
    if (cb->pos >= BUFFER_SIZE) {
        cb->pos -= BUFFER_SIZE;
    }

    return (int)size;
}

int read_circular_buffer(CircularBuffer *cb, char *data, size_t size) {
    size_t data_left = BUFFER_SIZE - cb->pos;

    if (size > data_left) {
        return -1;
    }

    memcpy(data, cb->buffer + cb->pos, size);
    cb->pos += size;
    if (cb->pos >= BUFFER_SIZE) {
        cb->pos -= BUFFER_SIZE;
    }

    return (int)size;
}

int main(int argc, char **argv) {
    CircularBuffer cb;
    init_circular_buffer(&cb);

    const char *input = "Performance-critical component example";
    int result;

    result = write_circular_buffer(&cb, input, strlen(input) + 1);
    if (result < 0) {
        fprintf(stderr, "Error writing to circular buffer\n");
        exit(1);
    }

    char output[BUFFER_SIZE];
    size_t size = BUFFER_SIZE - 1;

    result = read_circular_buffer(&cb, output, size);
    if (result < 0) {
        fprintf(stderr, "Error reading from circular buffer\n");
        exit(1);
    }

    output[result] = '\0';
    printf("Read data: %s\n", output);

    return 0;
}