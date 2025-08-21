//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

typedef struct {
    char *data;
    int size;
} Buffer;

void compress(Buffer *buffer) {
    char *compressed = malloc(buffer->size);
    int compressed_size = 0;

    int count = 1;
    char prev = buffer->data[0];

    for (int i = 1; i < buffer->size; i++) {
        if (buffer->data[i] == prev) {
            count++;
        } else {
            compressed[compressed_size++] = prev;
            compressed[compressed_size++] = count;
            prev = buffer->data[i];
            count = 1;
        }
    }

    compressed[compressed_size++] = prev;
    compressed[compressed_size++] = count;

    free(buffer->data);
    buffer->data = compressed;
    buffer->size = compressed_size;
}

void decompress(Buffer *buffer) {
    char *decompressed = malloc(MAX_SIZE);
    int decompressed_size = 0;

    for (int i = 0; i < buffer->size; i += 2) {
        char c = buffer->data[i];
        int count = buffer->data[i + 1];

        for (int j = 0; j < count; j++) {
            decompressed[decompressed_size++] = c;
        }
    }

    free(buffer->data);
    buffer->data = decompressed;
    buffer->size = decompressed_size;
}

int main() {
    char *input = "aaabbbccccdddeee";
    int input_size = strlen(input);

    Buffer buffer;
    buffer.data = malloc(input_size);
    buffer.size = input_size;
    memcpy(buffer.data, input, input_size);

    compress(&buffer);
    printf("Compressed: %s\n", buffer.data);

    decompress(&buffer);
    printf("Decompressed: %s\n", buffer.data);

    free(buffer.data);
    return 0;
}