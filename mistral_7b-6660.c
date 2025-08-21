//MISTRAL-7B DATASET v1.0 Category: Digital Watermarking ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define WIDTH 512
#define HEIGHT 512

typedef struct RGB {
    uint8_t blue;
    uint8_t green;
    uint8_t red;
} RGB;

void watermark(RGB *image, int32_t width, int32_t height) {
    const char watermark[] = "DIGITAL WATERMARK";
    int32_t i, j, len = strlen(watermark);

    for (i = 0; i < height && i < HEIGHT - len; i++) {
        for (j = 0; j < width && j < WIDTH - len; j++) {
            if (i + len < height && j + len < WIDTH) {
                memset(&image[i * WIDTH + j], 0xFF, len * 3);
            }
        }
    }
}

int main() {
    FILE *input, *output;
    RGB *image;
    int32_t i, j;

    input = fopen("input.raw", "rb");
    if (!input) {
        perror("Error opening input file");
        return 1;
    }

    image = malloc(WIDTH * HEIGHT * sizeof(RGB));
    if (!image) {
        perror("Error allocating memory for image");
        fclose(input);
        return 1;
    }

    fread(image, sizeof(RGB), WIDTH * HEIGHT, input);
    fclose(input);

    watermark(image, WIDTH, HEIGHT);

    output = fopen("output.raw", "wb");
    if (!output) {
        perror("Error opening output file");
        free(image);
        return 1;
    }

    fwrite(image, sizeof(RGB), WIDTH * HEIGHT, output);
    fclose(output);

    free(image);

    printf("Watermark applied successfully!\n");

    return 0;
}