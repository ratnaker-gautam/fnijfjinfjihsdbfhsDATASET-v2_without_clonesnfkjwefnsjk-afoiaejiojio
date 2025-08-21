//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 512
#define HEIGHT 512

typedef struct {
    unsigned char r, g, b;
} pixel;

int main() {
    FILE *input, *output;
    pixel image[WIDTH][HEIGHT];
    int i, j;

    // Open the input image file
    input = fopen("input.bmp", "rb");
    if (input == NULL) {
        printf("Error opening input image file\n");
        return 1;
    }

    // Read the image data from the input file
    fread(image, sizeof(pixel), WIDTH * HEIGHT, input);
    fclose(input);

    // Flip the image horizontally
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH / 2; j++) {
            pixel temp = image[i][j];
            image[i][j] = image[i][WIDTH - j - 1];
            image[i][WIDTH - j - 1] = temp;
        }
    }

    // Increase the brightness of the image
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            image[i][j].r += 50;
            image[i][j].g += 50;
            image[i][j].b += 50;
        }
    }

    // Decrease the contrast of the image
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            image[i][j].r = (image[i][j].r - 128) / 2 + 128;
            image[i][j].g = (image[i][j].g - 128) / 2 + 128;
            image[i][j].b = (image[i][j].b - 128) / 2 + 128;
        }
    }

    // Open the output image file
    output = fopen("output.bmp", "wb");
    if (output == NULL) {
        printf("Error opening output image file\n");
        return 1;
    }

    // Write the image data to the output file
    fwrite(image, sizeof(pixel), WIDTH * HEIGHT, output);
    fclose(output);

    return 0;
}