//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 256

typedef struct {
    unsigned char data;
    unsigned int count;
} CompressedData;

void compress(unsigned char *input, unsigned int input_length, FILE *output) {
    unsigned int current_index = 0;
    CompressedData compressed_data;

    while (current_index < input_length) {
        if (input[current_index] != input[current_index + 1]) {
            compressed_data.data = input[current_index];
            compressed_data.count = 1;

            if (current_index > 0) {
                fwrite(&compressed_data, sizeof(CompressedData), 1, output);
            }

            current_index++;
        } else {
            compressed_data.count++;
        }
    }

    if (current_index < input_length) {
        compressed_data.data = input[current_index];
        fwrite(&compressed_data, sizeof(CompressedData), 1, output);
    }
}

void decompress(unsigned char *output, const unsigned int output_length, FILE *input) {
    CompressedData compressed_data;
    unsigned int current_index = 0;

    while (current_index < output_length) {
        fread(&compressed_data, sizeof(CompressedData), 1, input);

        while (compressed_data.count > 0) {
            output[current_index] = compressed_data.data;
            current_index++;
            compressed_data.count--;
        }
    }
}

int main() {
    unsigned char input[] = { 0x00, 0xAA, 0xAA, 0xAA, 0xAA, 0xAB, 0xAB, 0xAB, 0xAB, 0x00, 0x01, 0x01, 0x01, 0x01 };
    unsigned char output[sizeof(input)];
    unsigned int input_length = sizeof(input);
    FILE *input_file = fopen("input.bin", "wb");
    FILE *output_file = fopen("output.bin", "wb");

    compress(input, input_length, input_file);
    fclose(input_file);

    input_file = fopen("input.bin", "rb");
    decompress(output, sizeof(output), input_file);
    fclose(input_file);

    printf("Input: ");
    for (unsigned int i = 0; i < sizeof(input); i++) {
        printf("%02X ", input[i]);
    }
    printf("\n");

    printf("Output: ");
    for (unsigned int i = 0; i < sizeof(output); i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");

    return 0;
}