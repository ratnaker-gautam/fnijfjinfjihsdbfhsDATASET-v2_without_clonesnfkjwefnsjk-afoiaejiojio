//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256

void compress(const unsigned char *input, unsigned char *output, size_t size) {
    unsigned char current = input[0];
    size_t index = 0;
    size_t count = 1;

    output[index++] = current;

    for (size_t i = 1; i < size; i++) {
        if (input[i] == current) {
            count++;
        } else {
            output[index++] = (unsigned char)(count | 0x80);
            current = input[i];
            count = 1;
        }
    }

    output[index++] = (unsigned char)(count | 0x80);
}

void decompress(const unsigned char *input, unsigned char *output, size_t size) {
    size_t index = 0;
    size_t count = 0;

    while (index < size) {
        if ((input[index] & 0x80) != 0x80) {
            for (size_t i = 0; i < (size_t)(input[index]); i++) {
                output[index++] = input[index++];
            }
        } else {
            count = input[index++] & 0x7f;
            output[index++] = input[index++];
        }
    }
}

int main() {
    unsigned char input[BUFFER_SIZE] = { 0 };
    unsigned char output[BUFFER_SIZE] = { 0 };

    fread(input, sizeof(unsigned char), BUFFER_SIZE, stdin);

    size_t size = strlen((const char *)input);

    compress(input, output, size);

    printf("Compressed data:\n");
    for (size_t i = 0; i < size; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");

    size_t decompressed_size = size;

    decompress(output, input, size);

    printf("Decompressed data:\n");
    for (size_t i = 0; i < decompressed_size; i++) {
        printf("%02X ", input[i]);
    }
    printf("\n");

    return 0;
}