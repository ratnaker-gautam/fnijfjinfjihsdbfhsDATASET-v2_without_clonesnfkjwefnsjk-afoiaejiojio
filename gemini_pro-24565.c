//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

typedef struct {
    char *data;
    int size;
} Buffer;

void init_buffer(Buffer *buffer) {
    buffer->data = malloc(MAX_SIZE);
    buffer->size = 0;
}

void free_buffer(Buffer *buffer) {
    free(buffer->data);
    buffer->data = NULL;
    buffer->size = 0;
}

int compress(Buffer *input, Buffer *output) {
    int i, j, k;
    char *ptr;

    // Find the first repeated character.
    for (i = 0; i < input->size; i++) {
        ptr = input->data + i + 1;
        for (j = i + 1; j < input->size; j++) {
            if (*ptr == input->data[j]) {
                break;
            }
            ptr++;
        }
        if (j < input->size) {
            break;
        }
    }

    // If there is no repeated character, return the original buffer.
    if (i == input->size) {
        output->data = malloc(input->size);
        memcpy(output->data, input->data, input->size);
        output->size = input->size;
        return 0;
    }

    // Compress the buffer.
    output->data = malloc(MAX_SIZE);
    output->size = 0;
    for (k = 0; k < i; k++) {
        output->data[output->size++] = input->data[k];
    }
    for (j = i + 1; j < input->size; j++) {
        if (input->data[j] == input->data[i]) {
            output->data[output->size++] = input->data[i];
            output->data[output->size++] = j - i;
            i = j;
        }
    }
    output->data[output->size++] = input->data[i];

    return 0;
}

int main() {
    Buffer input, output;
    char *data;
    int size;

    // Get the input data.
    data = "Hello, world!";
    size = strlen(data);
    init_buffer(&input);
    memcpy(input.data, data, size);
    input.size = size;

    // Compress the data.
    init_buffer(&output);
    compress(&input, &output);

    // Print the compressed data.
    for (int i = 0; i < output.size; i++) {
        printf("%c", output.data[i]);
    }
    printf("\n");

    // Free the buffers.
    free_buffer(&input);
    free_buffer(&output);

    return 0;
}