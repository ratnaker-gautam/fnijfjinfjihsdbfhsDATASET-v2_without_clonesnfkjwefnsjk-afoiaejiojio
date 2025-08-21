//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define WIDTH 512
#define HEIGHT 512

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} pixel;

void rle_compress(const pixel *input, size_t length, uint8_t *output) {
    size_t index = 0;
    pixel prev = input[0];

    for (size_t i = 1; i < length; ++i) {
        if (input[i].r == prev.r && input[i].g == prev.g && input[i].b == prev.b) {
            output[index++] += 1;
        } else {
            output[index++] = prev.r;
            if (index % 3 != 0) {
                output[index++] = prev.g;
                output[index++] = prev.b;
            }
        }

        prev = input[i];
    }

    if (index % 3 != 0) {
        output[index++] = prev.r;
        output[index++] = prev.g;
        output[index++] = prev.b;
    }
}

int main() {
    pixel image[WIDTH][HEIGHT];
    FILE *input_file, *output_file;
    uint8_t compressed_data[3 * (WIDTH * HEIGHT)];

    input_file = fopen("input.raw", "rb");

    if (input_file == NULL) {
        fprintf(stderr, "Could not open input file.\n");
        return EXIT_FAILURE;
    }

    fread(image, sizeof(pixel), WIDTH * HEIGHT, input_file);
    fclose(input_file);

    rle_compress(image, WIDTH * HEIGHT, compressed_data);

    output_file = fopen("output.bin", "wb");

    if (output_file == NULL) {
        fprintf(stderr, "Could not open output file.\n");
        return EXIT_FAILURE;
    }

    fwrite(compressed_data, sizeof(uint8_t), 3 * (WIDTH * HEIGHT), output_file);
    fclose(output_file);

    printf("Compression completed successfully.\n");

    return EXIT_SUCCESS;
}