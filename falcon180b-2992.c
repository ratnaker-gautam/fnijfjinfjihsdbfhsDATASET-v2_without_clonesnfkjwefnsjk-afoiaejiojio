//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 512
#define WIDTH 512

int main() {
    int image[HEIGHT][WIDTH];
    int flipImage[HEIGHT][WIDTH];
    int brightnessImage[HEIGHT][WIDTH];
    int contrastImage[HEIGHT][WIDTH];
    int i, j;

    // Read in the image
    FILE *fp = fopen("image.raw", "rb");
    if (fp == NULL) {
        printf("Error: cannot open input file.\n");
        exit(1);
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            fread(&image[i][j], sizeof(int), 1, fp);
        }
    }

    fclose(fp);

    // Flip the image
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            flipImage[i][j] = image[HEIGHT - i - 1][j];
        }
    }

    // Adjust brightness
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            brightnessImage[i][j] = (int) (image[i][j] * 1.5);
        }
    }

    // Adjust contrast
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            contrastImage[i][j] = (int) ((image[i][j] - 128) * 2);
        }
    }

    // Save the modified images
    FILE *fp1 = fopen("flip.raw", "wb");
    FILE *fp2 = fopen("brightness.raw", "wb");
    FILE *fp3 = fopen("contrast.raw", "wb");

    if (fp1 == NULL || fp2 == NULL || fp3 == NULL) {
        printf("Error: cannot create output file.\n");
        exit(1);
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            fwrite(&flipImage[i][j], sizeof(int), 1, fp1);
            fwrite(&brightnessImage[i][j], sizeof(int), 1, fp2);
            fwrite(&contrastImage[i][j], sizeof(int), 1, fp3);
        }
    }

    fclose(fp1);
    fclose(fp2);
    fclose(fp3);

    printf("Image processing completed successfully.\n");

    return 0;
}