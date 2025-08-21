//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 256
#define HEIGHT 256

int main() {
    int i, j;
    FILE *input_file, *output_file;
    unsigned char input_image[WIDTH][HEIGHT], output_image[WIDTH][HEIGHT];

    // Read input image from file
    input_file = fopen("input.bmp", "rb");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }
    fread(input_image, sizeof(unsigned char), WIDTH*HEIGHT, input_file);
    fclose(input_file);

    // Flip image horizontally
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH/2; j++) {
            unsigned char temp = input_image[i][j];
            input_image[i][j] = input_image[i][WIDTH-1-j];
            input_image[i][WIDTH-1-j] = temp;
        }
    }

    // Adjust brightness and contrast
    int brightness = 50; // Increase brightness by 50%
    int contrast = 150; // Increase contrast by 150%
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int value = input_image[i][j];
            value += brightness;
            value = (value * contrast) / 256;
            output_image[i][j] = value;
        }
    }

    // Write output image to file
    output_file = fopen("output.bmp", "wb");
    if (output_file == NULL) {
        printf("Error: could not open output file.\n");
        return 1;
    }
    fwrite(output_image, sizeof(unsigned char), WIDTH*HEIGHT, output_file);
    fclose(output_file);

    printf("Image processing completed successfully.\n");
    return 0;
}