//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 1024

void compress(unsigned char *input, unsigned char *output, size_t length) {
    size_t index = 0;
    unsigned char current_byte = input[0];
    size_t count = 1;

    while (index < length) {
        if (input[index] == current_byte) {
            count++;
        } else {
            if (count > 1) {
                output[index] = current_byte;
                output[index + 1] = count;
                index += 2;
                current_byte = input[index];
                count = 1;
            } else {
                output[index] = current_byte;
                index++;
                current_byte = input[index];
            }
        }
        index++;
    }

    if (count > 1) {
        output[index] = current_byte;
        output[index + 1] = count;
        index += 2;
    }
}

void decompress(unsigned char *input, unsigned char *output, size_t length) {
    size_t index = 0;
    size_t byte_index = 0;

    while (index < length) {
        if (input[index] & 0x80) {
            size_t count = input[index++] | ~0;
            size_t current_byte_index = byte_index;

            while (count--) {
                output[current_byte_index++] = input[index++];
            }
        } else {
            output[index++] = input[index++];
        }
    }
}

int main() {
    unsigned char input[BUFFER_SIZE] = {0};
    unsigned char output[2 * BUFFER_SIZE] = {0};
    size_t length = 0;

    fread(input, sizeof(unsigned char), BUFFER_SIZE, stdin);
    length = BUFFER_SIZE;

    compress(input, output, length);

    fwrite(output, sizeof(unsigned char), 2 * length, stdout);

    return 0;
}