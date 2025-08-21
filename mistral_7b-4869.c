//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

typedef struct {
    unsigned char byte;
    unsigned short count;
} sequence;

int compress(unsigned char *input, unsigned char *output, size_t length) {
    size_t current_index = 0;
    size_t output_index = 0;
    size_t sequence_length = 1;
    sequence current_sequence;

    while (current_index < length) {
        if (current_index + sequence_length < length && input[current_index] == input[current_index + sequence_length]) {
            current_sequence.count++;
            sequence_length++;
        } else {
            if (current_sequence.count > 1) {
                *output++ = current_sequence.byte;
                *output++ = (unsigned char)(current_sequence.count >> 8);
                *output++ = (unsigned char)(current_sequence.count & 0xFF);
                current_sequence.byte = input[current_index];
                current_sequence.count = 1;
                sequence_length = 1;
            } else {
                *output++ = input[current_index];
            }
            current_index++;
        }
    }

    if (current_sequence.count > 1) {
        *output++ = current_sequence.byte;
        *output++ = (unsigned char)(current_sequence.count >> 8);
        *output++ = (unsigned char)(current_sequence.count & 0xFF);
    }

    return output - input;
}

int main() {
    unsigned char input[BUFFER_SIZE] = { 0 };
    unsigned char output[BUFFER_SIZE * 2] = { 0 };
    size_t length;

    printf("Enter the data to compress (up to %ld bytes):\n", BUFFER_SIZE);
    fread(input, 1, BUFFER_SIZE, stdin);
    length = BUFFER_SIZE;

    length = compress(input, output, length);

    printf("Compressed data length: %ld bytes\n", length);

    printf("Compressed data:\n");
    for (size_t i = 0; i < length; i++) {
        printf("%02X", output[i]);
    }
    printf("\n");

    return 0;
}