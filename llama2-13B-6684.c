//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1024
#define BUFFER_SIZE 128

typedef struct {
    char *data;
    size_t len;
} buffer_t;

void compress(buffer_t *buffer) {
    size_t i, j, k;
    char c, d;
    size_t repeat = 0;

    for (i = 0; i < buffer->len; i++) {
        c = buffer->data[i];
        repeat = 0;

        for (j = i + 1; j < buffer->len; j++) {
            d = buffer->data[j];
            if (c == d) {
                repeat++;
                if (repeat > 3) {
                    buffer->data[i] = '*';
                    buffer->data[j] = '*';
                    buffer->len -= 2;
                    break;
                }
            } else {
                repeat = 0;
            }
        }
    }
}

int main() {
    buffer_t buffer = {
        .data = "The quick brown fox jumps over the lazy dog",
        .len = strlen("The quick brown fox jumps over the lazy dog")
    };

    compress(&buffer);

    printf("Compressed string: %s\n", buffer.data);

    return 0;
}