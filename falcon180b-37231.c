//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 256
#define HEIGHT 256
#define MAX_VALUE 255

int main() {
    int input_image[WIDTH][HEIGHT];
    int output_image[WIDTH][HEIGHT];

    // Read input image from file
    FILE* input_file = fopen("input.bmp", "rb");
    if (input_file == NULL) {
        printf("Error: could not open input file\n");
        return 1;
    }

    fread(input_image, sizeof(int), WIDTH*HEIGHT, input_file);
    fclose(input_file);

    // Flip the input image vertically
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            output_image[i][j] = input_image[HEIGHT-1-i][j];
        }
    }

    // Adjust brightness and contrast of the flipped image
    int brightness = 100;
    int contrast = 50;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int value = output_image[i][j];

            value += brightness;

            if (value < 0) {
                value = 0;
            } else if (value > MAX_VALUE) {
                value = MAX_VALUE;
            }

            value = (value * contrast) / 100;

            output_image[i][j] = value;
        }
    }

    // Save the processed image to file
    FILE* output_file = fopen("output.bmp", "wb");
    if (output_file == NULL) {
        printf("Error: could not open output file\n");
        return 1;
    }

    fwrite(output_image, sizeof(int), WIDTH*HEIGHT, output_file);
    fclose(output_file);

    printf("Image processing completed successfully.\n");

    return 0;
}