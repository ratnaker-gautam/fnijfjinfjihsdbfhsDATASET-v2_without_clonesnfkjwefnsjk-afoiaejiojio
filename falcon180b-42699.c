//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define IMAGE_SIZE 512
#define WATERMARK_SIZE 64

// Function to generate a random number between 0 and 1
double randDouble() {
    return rand() / (double)RAND_MAX;
}

// Function to apply the watermark to the image
void applyWatermark(double *image, double *watermark, int width, int height) {
    int i, j, k;
    double alpha = randDouble(); // Random alpha value between 0 and 1

    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            for (k = 0; k < 3; k++) {
                image[i*width*3 + j*3 + k] = watermark[k] * alpha + image[i*width*3 + j*3 + k] * (1 - alpha);
            }
        }
    }
}

// Function to read the image from a file
void readImage(char *filename, double *image, int width, int height) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    int i, j, k;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            for (k = 0; k < 3; k++) {
                fread(&image[i*width*3 + j*3 + k], sizeof(double), 1, fp);
            }
        }
    }

    fclose(fp);
}

// Function to write the watermarked image to a file
void writeImage(char *filename, double *image, int width, int height) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    int i, j, k;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            for (k = 0; k < 3; k++) {
                fwrite(&image[i*width*3 + j*3 + k], sizeof(double), 1, fp);
            }
        }
    }

    fclose(fp);
}

// Function to generate a random watermark
void generateWatermark(double *watermark) {
    int i;
    for (i = 0; i < WATERMARK_SIZE; i++) {
        watermark[i] = randDouble();
    }
}

int main() {
    srand(time(NULL));

    double image[IMAGE_SIZE*IMAGE_SIZE*3];
    double watermark[WATERMARK_SIZE*3];

    // Read the image from a file
    readImage("image.raw", image, IMAGE_SIZE, IMAGE_SIZE);

    // Generate a random watermark
    generateWatermark(watermark);

    // Apply the watermark to the image
    applyWatermark(image, watermark, IMAGE_SIZE, IMAGE_SIZE);

    // Write the watermarked image to a file
    writeImage("watermarked_image.raw", image, IMAGE_SIZE, IMAGE_SIZE);

    return 0;
}