//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 256
#define HEIGHT 256

int main() {
    int i, j;
    int img[WIDTH][HEIGHT];
    int flipped_img[WIDTH][HEIGHT];
    int brightness_img[WIDTH][HEIGHT];
    int contrast_img[WIDTH][HEIGHT];

    // Initialize the image with random values
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            img[i][j] = rand() % 256;
        }
    }

    // Flip the image
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            flipped_img[i][j] = img[WIDTH - i - 1][j];
        }
    }

    // Adjust the brightness
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            brightness_img[i][j] = (int) (img[i][j] * 1.5);
        }
    }

    // Adjust the contrast
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            contrast_img[i][j] = (int) ((img[i][j] - 128) * 2);
        }
    }

    // Save the images
    FILE *fp1, *fp2, *fp3, *fp4;
    fp1 = fopen("original.bmp", "wb");
    fp2 = fopen("flipped.bmp", "wb");
    fp3 = fopen("brightness.bmp", "wb");
    fp4 = fopen("contrast.bmp", "wb");

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            fprintf(fp1, "%c", img[i][j]);
            fprintf(fp2, "%c", flipped_img[i][j]);
            fprintf(fp3, "%c", brightness_img[i][j]);
            fprintf(fp4, "%c", contrast_img[i][j]);
        }
    }

    fclose(fp1);
    fclose(fp2);
    fclose(fp3);
    fclose(fp4);

    return 0;
}