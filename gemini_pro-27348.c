//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 600
#define CHANNELS 3

typedef struct {
    unsigned char r, g, b;
} pixel;

pixel image[WIDTH][HEIGHT];

int main() {
    FILE *fp = fopen("image.bmp", "rb");
    if (!fp) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Read the file header
    unsigned char header[54];
    fread(header, sizeof(header), 1, fp);

    // Check if the file is a valid BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: Invalid BMP file\n");
        fclose(fp);
        return EXIT_FAILURE;
    }

    // Read the image data
    fread(image, sizeof(pixel), WIDTH * HEIGHT, fp);
    fclose(fp);

    // Invert the colors of the image
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j].r = 255 - image[i][j].r;
            image[i][j].g = 255 - image[i][j].g;
            image[i][j].b = 255 - image[i][j].b;
        }
    }

    // Write the inverted image to a new file
    fp = fopen("inverted.bmp", "wb");
    if (!fp) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Write the file header
    fwrite(header, sizeof(header), 1, fp);

    // Write the image data
    fwrite(image, sizeof(pixel), WIDTH * HEIGHT, fp);
    fclose(fp);

    return EXIT_SUCCESS;
}