//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define NUM_ROWS 256
#define NUM_COLS 256
#define WATERMARK_SIZE 64
#define MAX_VALUE 255

int main(int argc, char *argv[]) {
    int watermark[WATERMARK_SIZE]; // watermark to be embedded
    int image[NUM_ROWS][NUM_COLS]; // image to be watermarked
    int i, j, k;
    int threshold = 100; // threshold value for watermarking
    int alpha = 5; // alpha value for watermarking

    // generate random watermark
    for (i = 0; i < WATERMARK_SIZE; i++) {
        watermark[i] = rand() % MAX_VALUE;
    }

    // read image file
    FILE *fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        printf("Error: could not open image file.\n");
        exit(1);
    }

    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            fread(&image[i][j], sizeof(int), 1, fp);
        }
    }

    fclose(fp);

    // embed watermark
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            if (image[i][j] > threshold) {
                image[i][j] += alpha * watermark[k];
            } else {
                image[i][j] -= alpha * watermark[k];
            }
            k++;
            if (k >= WATERMARK_SIZE) {
                k = 0;
            }
        }
    }

    // write watermarked image file
    fp = fopen("watermarked_image.bmp", "wb");
    if (fp == NULL) {
        printf("Error: could not open watermarked image file.\n");
        exit(1);
    }

    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            fwrite(&image[i][j], sizeof(int), 1, fp);
        }
    }

    fclose(fp);

    printf("Watermarking completed successfully.\n");

    return 0;
}