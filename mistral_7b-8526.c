//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE 1024
#define MIN_LENGTH 3

typedef struct {
    unsigned char data[BUF_SIZE];
    size_t pos;
} CompressBuffer;

void compress(unsigned char *input, size_t length, CompressBuffer *cb) {
    unsigned char current = input[0];
    size_t i = 0;
    cb->pos = 0;

    while (i < length) {
        if (i + MIN_LENGTH <= length && input[i] == input[i + 1] && input[i + 1] == input[i + 2]) {
            cb->data[cb->pos++] = (unsigned char)(i + 1 - cb->pos);
            cb->data[cb->pos++] = current;
            i += 3;
        } else {
            cb->data[cb->pos++] = current;
            i++;
            current = input[i];
        }
    }

    if (current != 0)
        cb->data[cb->pos++] = current;
}

size_t decompress(CompressBuffer *cb, unsigned char *output) {
    size_t i = 0, j = 0;

    while (i < cb->pos) {
        if (cb->data[i] > MIN_LENGTH) {
            size_t len = cb->data[i++];
            memcpy(output + j, cb->data + i, len);
            j += len;
        } else {
            output[j++] = cb->data[i++];
        }
    }

    return j;
}

int main() {
    unsigned char input[] = {0x01, 0x01, 0x01, 0x01, 0x02, 0x03, 0x03, 0x03};
    size_t input_length = sizeof(input) / sizeof(unsigned char);

    CompressBuffer cb;
    cb.pos = 0;

    compress(input, input_length, &cb);

    unsigned char output[input_length];
    size_t output_length = decompress(&cb, output);

    for (size_t i = 0; i < output_length; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");

    return 0;
}