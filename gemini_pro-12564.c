//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 1024

unsigned char image[MAX_SIZE][MAX_SIZE];
unsigned char watermark[MAX_SIZE][MAX_SIZE];
unsigned char watermarkedImage[MAX_SIZE][MAX_SIZE];

double alpha = 0.5;  // Watermark strength

void loadImages(char *imageFile, char *watermarkFile) {
    FILE *fp;
    int i, j;

    // Load the image
    fp = fopen(imageFile, "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error opening image file\n");
        exit(1);
    }
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            fread(&image[i][j], 1, 1, fp);
        }
    }
    fclose(fp);

    // Load the watermark
    fp = fopen(watermarkFile, "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error opening watermark file\n");
        exit(1);
    }
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            fread(&watermark[i][j], 1, 1, fp);
        }
    }
    fclose(fp);
}

void embedWatermark() {
    int i, j;

    // Embed the watermark
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            watermarkedImage[i][j] = (unsigned char)(image[i][j] + alpha * watermark[i][j]);
        }
    }
}

void saveImage(char *outputFile) {
    FILE *fp;
    int i, j;

    // Save the watermarked image
    fp = fopen(outputFile, "wb");
    if (fp == NULL) {
        fprintf(stderr, "Error opening output file\n");
        exit(1);
    }
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            fwrite(&watermarkedImage[i][j], 1, 1, fp);
        }
    }
    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <image file> <watermark file> <output file> <alpha>\n", argv[0]);
        exit(1);
    }

    loadImages(argv[1], argv[2]);
    alpha = atof(argv[4]);
    embedWatermark();
    saveImage(argv[3]);

    return 0;
}