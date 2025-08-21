//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100
#define MAX_VALUE 255

int main(int argc, char **argv) {
    unsigned char image[HEIGHT][WIDTH];
    unsigned char flipped_image[HEIGHT][WIDTH];
    int i, j;

    // Read in the image from a file
    FILE *fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        printf("Error: Could not open image file.\n");
        return 1;
    }

    fread(image, sizeof(unsigned char), HEIGHT * WIDTH, fp);
    fclose(fp);

    // Flip the image horizontally
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH / 2; j++) {
            unsigned char temp = image[i][j];
            image[i][j] = image[i][WIDTH - j - 1];
            image[i][WIDTH - j - 1] = temp;
        }
    }

    // Change the brightness and contrast of the image
    int brightness = 50;
    int contrast = 30;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int value = image[i][j];
            value += brightness;
            value = (value * contrast) / 100;
            value = value > MAX_VALUE? MAX_VALUE : value;
            value = value < 0? 0 : value;
            flipped_image[i][j] = value;
        }
    }

    // Save the modified image to a file
    fp = fopen("flipped_image.bmp", "wb");
    if (fp == NULL) {
        printf("Error: Could not open output file.\n");
        return 1;
    }

    fwrite(flipped_image, sizeof(unsigned char), HEIGHT * WIDTH, fp);
    fclose(fp);

    printf("Image flipped and saved successfully.\n");

    return 0;
}