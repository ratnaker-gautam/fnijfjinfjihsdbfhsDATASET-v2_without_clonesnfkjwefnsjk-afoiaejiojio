//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_HEIGHT 1024
#define MAX_WIDTH 1024

// Function to read image from file and store it in a 2D array
void readImage(char *filename, int **image, int *height, int *width) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }

    fseek(fp, 0, SEEK_END);
    long filesize = ftell(fp);
    rewind(fp);

    *image = (int *) malloc(filesize);
    fread(*image, sizeof(int), filesize / sizeof(int), fp);

    fclose(fp);

    *height = filesize / (*width) / sizeof(int);
}

// Function to write image to file
void writeImage(char *filename, int **image, int height, int width) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }

    fwrite(*image, sizeof(int), height * width, fp);

    fclose(fp);
}

// Function to flip an image horizontally
void flipHorizontal(int **image, int height, int width) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width / 2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][width - j - 1];
            image[i][width - j - 1] = temp;
        }
    }
}

// Function to change brightness and contrast of an image
void changeBrightnessContrast(int **image, int height, int width, float brightness, float contrast) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int value = image[i][j];

            value = (int) ((value * contrast) + (brightness - contrast * 255));

            if (value < 0)
                value = 0;
            else if (value > 255)
                value = 255;

            image[i][j] = value;
        }
    }
}

// Function to display an image on the console
void displayImage(int **image, int height, int width) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Read image from file
    char filename[100] = "input.bmp";
    int **image;
    int height, width;
    readImage(filename, &image, &height, &width);

    // Flip the image horizontally
    flipHorizontal(image, height, width);

    // Change brightness and contrast of the image
    float brightness = 1.5;
    float contrast = 1.2;
    changeBrightnessContrast(image, height, width, brightness, contrast);

    // Write the modified image to a new file
    char outputfilename[100] = "output.bmp";
    writeImage(outputfilename, image, height, width);

    // Display the original and modified images on the console
    printf("Original image:\n");
    displayImage(image, height, width);

    printf("\nModified image:\n");
    displayImage(image, height, width);

    return 0;
}