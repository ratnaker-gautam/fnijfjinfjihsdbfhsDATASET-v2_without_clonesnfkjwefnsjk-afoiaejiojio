//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define ROWS 100
#define COLS 100
#define MAX_VALUE 255

int main() {
    int i, j;
    FILE *fp;
    unsigned char image[ROWS][COLS];

    // Open input image file
    fp = fopen("input_image.bmp", "rb");
    if (fp == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    // Read input image data
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            fread(&image[i][j], 1, 1, fp);
        }
    }

    // Flip image horizontally
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS/2; j++) {
            unsigned char temp = image[i][j];
            image[i][j] = image[i][COLS-1-j];
            image[i][COLS-1-j] = temp;
        }
    }

    // Adjust brightness and contrast
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int brightness = (int)round(image[i][j] * 1.5);
            int contrast = (int)round(brightness * 0.8);
            if (brightness > MAX_VALUE) {
                brightness = MAX_VALUE;
            }
            if (contrast > MAX_VALUE) {
                contrast = MAX_VALUE;
            }
            image[i][j] = (unsigned char)contrast;
        }
    }

    // Write output image data
    fp = fopen("output_image.bmp", "wb");
    if (fp == NULL) {
        printf("Error: Could not open output file.\n");
        exit(1);
    }
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            fwrite(&image[i][j], 1, 1, fp);
        }
    }

    // Close files
    fclose(fp);
    return 0;
}