//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100

int main(void) {
    int matrix[HEIGHT][WIDTH];
    int i, j;

    // Initialize matrix with random values
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            matrix[i][j] = rand() % 256;
        }
    }

    // Flip the matrix horizontally
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH/2; j++) {
            int temp = matrix[i][j];
            matrix[i][j] = matrix[i][WIDTH-1-j];
            matrix[i][WIDTH-1-j] = temp;
        }
    }

    // Adjust brightness and contrast
    float brightness = 1.5;
    float contrast = 0.8;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            matrix[i][j] = (int) ((matrix[i][j] * brightness) + 128);
            matrix[i][j] = (int) (((matrix[i][j] - 128) * contrast) + 128);
        }
    }

    // Save the modified matrix as an image file
    FILE *fp;
    fp = fopen("output.bmp", "wb");
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }
    fprintf(fp, "BM\n");
    fprintf(fp, "%d %d 0 0\n", WIDTH, HEIGHT);
    fprintf(fp, "24\n");
    for (i = HEIGHT-1; i >= 0; i--) {
        for (j = 0; j < WIDTH; j++) {
            fprintf(fp, "%c%c%c", matrix[i][j]>>16 & 0xFF, matrix[i][j]>>8 & 0xFF, matrix[i][j] & 0xFF);
        }
    }
    fclose(fp);

    return 0;
}