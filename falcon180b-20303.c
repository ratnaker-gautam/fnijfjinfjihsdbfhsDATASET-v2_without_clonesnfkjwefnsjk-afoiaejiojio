//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512

int main(int argc, char **argv) {
    int i, j, k;
    unsigned char image[WIDTH][HEIGHT];
    unsigned char flippedImage[WIDTH][HEIGHT];
    unsigned char processedImage[WIDTH][HEIGHT];
    FILE *inputFile, *outputFile;

    // Read input image
    inputFile = fopen("input.bmp", "rb");
    fread(image, sizeof(unsigned char), WIDTH*HEIGHT, inputFile);
    fclose(inputFile);

    // Flip image
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH/2; j++) {
            k = j;
            flippedImage[i][j] = image[i][WIDTH-1-j];
            flippedImage[i][WIDTH-1-j] = image[i][k];
        }
    }

    // Change brightness
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int brightness = (int) ((double) image[i][j] * 1.5);
            if (brightness > 255) {
                brightness = 255;
            }
            processedImage[i][j] = brightness;
        }
    }

    // Change contrast
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int contrast = (int) ((double) processedImage[i][j] * 1.5);
            if (contrast > 255) {
                contrast = 255;
            }
            if (contrast < 0) {
                contrast = 0;
            }
            processedImage[i][j] = contrast;
        }
    }

    // Save processed image
    outputFile = fopen("output.bmp", "wb");
    fwrite(processedImage, sizeof(unsigned char), WIDTH*HEIGHT, outputFile);
    fclose(outputFile);

    return 0;
}