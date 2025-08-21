//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 256
#define HEIGHT 256
#define MAX_VALUE 255

int main() {
    int i, j, k;
    unsigned char image[WIDTH][HEIGHT];
    unsigned char flipped_image[WIDTH][HEIGHT];

    // Read image data from file
    FILE *fp = fopen("image.dat", "rb");
    if (fp == NULL) {
        printf("Error: Unable to open image file.\n");
        exit(1);
    }
    fread(image, sizeof(unsigned char), WIDTH * HEIGHT, fp);
    fclose(fp);

    // Flip image horizontally
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH/2; j++) {
            k = j;
            while (k < WIDTH-j-1) {
                flipped_image[i][j] = image[i][k];
                flipped_image[i][WIDTH-j-1] = image[i][WIDTH-k-1];
                k++;
            }
        }
    }

    // Adjust brightness and contrast
    int brightness = 50;
    int contrast = 30;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int value = flipped_image[i][j];
            value += brightness;
            value = (value * contrast) / 100;
            if (value > MAX_VALUE) {
                value = MAX_VALUE;
            } else if (value < 0) {
                value = 0;
            }
            flipped_image[i][j] = value;
        }
    }

    // Write flipped image data to file
    fp = fopen("flipped_image.dat", "wb");
    if (fp == NULL) {
        printf("Error: Unable to open output file.\n");
        exit(1);
    }
    fwrite(flipped_image, sizeof(unsigned char), WIDTH * HEIGHT, fp);
    fclose(fp);

    printf("Image flipped and brightness/contrast adjusted successfully.\n");

    return 0;
}