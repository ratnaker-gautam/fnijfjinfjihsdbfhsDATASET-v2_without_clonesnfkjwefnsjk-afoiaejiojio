//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 256
#define HEIGHT 256
#define MAX_VALUE 255

int main() {
    int i, j;
    unsigned char image[WIDTH][HEIGHT];
    unsigned char flipped_image[WIDTH][HEIGHT];
    unsigned char brightened_image[WIDTH][HEIGHT];

    // Read image from file
    FILE *fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        printf("Error: Could not open image file.\n");
        return 1;
    }

    fseek(fp, 54, SEEK_SET); // Skip header
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            fread(&image[i][j], 1, 1, fp);
        }
    }
    fclose(fp);

    // Flip image
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            flipped_image[i][j] = image[HEIGHT - i - 1][j];
        }
    }

    // Brighten image
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            brightened_image[i][j] = image[i][j] + 50;
            if (brightened_image[i][j] > MAX_VALUE) {
                brightened_image[i][j] = MAX_VALUE;
            }
        }
    }

    // Save flipped and brightened images
    FILE *fp2 = fopen("flipped_image.bmp", "wb");
    if (fp2 == NULL) {
        printf("Error: Could not open flipped image file.\n");
        return 1;
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            fwrite(&flipped_image[i][j], 1, 1, fp2);
        }
    }
    fclose(fp2);

    FILE *fp3 = fopen("brightened_image.bmp", "wb");
    if (fp3 == NULL) {
        printf("Error: Could not open brightened image file.\n");
        return 1;
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            fwrite(&brightened_image[i][j], 1, 1, fp3);
        }
    }
    fclose(fp3);

    printf("Image flipped and brightened successfully!\n");

    return 0;
}