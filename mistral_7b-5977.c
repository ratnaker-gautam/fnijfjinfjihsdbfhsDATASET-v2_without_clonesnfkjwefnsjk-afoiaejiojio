//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: complex
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define WIDTH 320
#define HEIGHT 240
#define BUFFER_SIZE (WIDTH * HEIGHT * 3)

typedef struct pixel {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} __attribute__((packed));

void process_image(uint8_t* input_buffer, uint8_t* output_buffer) {
    struct pixel* input = (struct pixel*) input_buffer;
    struct pixel* output = (struct pixel*) output_buffer;
    uint8_t* buffer_end = input_buffer + BUFFER_SIZE;

    while (input < (struct pixel*) buffer_end) {
        // Apply a grayscale conversion
        uint8_t avg_color = (input->r + input->g + input->b) / 3;

        // Apply a gamma correction
        avg_color = (avg_color <= 0x80) ? avg_color * 0x100 / 0x80 : 0xFF - ((0xFF - avg_color) * 0x7F / (0x100 - 0x80));

        // Pack the grayscale value into the R, G, and B channels
        output->r = output->g = output->b = avg_color;

        input++;
        output++;
    }
}

int main() {
    uint8_t input_buffer[BUFFER_SIZE];
    uint8_t output_buffer[BUFFER_SIZE];

    // Load an image into the input buffer
    FILE* file = fopen("input.bmp", "rb");
    if (file == NULL) {
        fprintf(stderr, "Failed to open input file\n");
        return 1;
    }

    size_t bytes_read = fread(input_buffer, 1, BUFFER_SIZE, file);
    fclose(file);

    if (bytes_read != BUFFER_SIZE) {
        fprintf(stderr, "Failed to read input file completely\n");
        return 1;
    }

    process_image(input_buffer, output_buffer);

    // Save the processed image to an output file
    file = fopen("output.bmp", "wb");
    if (file == NULL) {
        fprintf(stderr, "Failed to open output file\n");
        return 1;
    }

    size_t bytes_written = fwrite(output_buffer, 1, BUFFER_SIZE, file);
    fclose(file);

    if (bytes_written != BUFFER_SIZE) {
        fprintf(stderr, "Failed to write output file completely\n");
        return 1;
    }

    return 0;
}