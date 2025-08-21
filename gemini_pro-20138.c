//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *data;
    size_t size;
} Buffer;

Buffer *create_buffer(size_t size) {
    Buffer *buffer = malloc(sizeof(Buffer));
    if (!buffer) {
        perror("malloc failed");
        return NULL;
    }

    buffer->data = malloc(size * sizeof(int));
    if (!buffer->data) {
        perror("malloc failed");
        free(buffer);
        return NULL;
    }

    buffer->size = size;

    return buffer;
}

void destroy_buffer(Buffer *buffer) {
    free(buffer->data);
    free(buffer);
}

int main() {
    srand(time(NULL));

    const size_t size = 10;
    Buffer *buffer = create_buffer(size);
    if (!buffer) {
        exit(1);
    }

    for (size_t i = 0; i < size; i++) {
        buffer->data[i] = rand() % 100;
    }

    for (size_t i = 0; i < size; i++) {
        printf("%d ", buffer->data[i]);
    }
    printf("\n");

    destroy_buffer(buffer);

    return 0;
}