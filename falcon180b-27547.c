//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_VALUE 255

// Function to read image data from file
void readImage(char *filename, unsigned char *image) {
    FILE *fp;
    fp = fopen(filename, "rb");
    if (!fp) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }
    fread(image, sizeof(unsigned char), WIDTH * HEIGHT, fp);
    fclose(fp);
}

// Function to write image data to file
void writeImage(char *filename, unsigned char *image) {
    FILE *fp;
    fp = fopen(filename, "wb");
    if (!fp) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }
    fwrite(image, sizeof(unsigned char), WIDTH * HEIGHT, fp);
    fclose(fp);
}

// Function to embed watermark into image
void embedWatermark(unsigned char *image, unsigned char *watermark, int strength) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            int index = (j * WIDTH) + i;
            int value = image[index];
            int watermarkValue = watermark[index];
            int newValue = (value + (strength * watermarkValue)) % MAX_VALUE;
            image[index] = newValue;
        }
    }
}

// Function to extract watermark from image
void extractWatermark(unsigned char *image, unsigned char *watermark) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            int index = (j * WIDTH) + i;
            int value = image[index];
            int watermarkValue = value % (MAX_VALUE / 2);
            watermark[index] = watermarkValue;
        }
    }
}

int main() {
    unsigned char image[WIDTH * HEIGHT];
    unsigned char watermark[WIDTH * HEIGHT];
    
    // Read image and watermark data from files
    readImage("image.bmp", image);
    readImage("watermark.bmp", watermark);
    
    // Embed watermark into image
    embedWatermark(image, watermark, 50);
    
    // Write watermarked image to file
    char outputFilename[100];
    sprintf(outputFilename, "watermarked_image.bmp");
    writeImage(outputFilename, image);
    
    printf("Watermarking completed successfully!\n");
    return 0;
}