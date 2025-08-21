//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 500
#define HEIGHT 500
#define NUM_PIXELS WIDTH * HEIGHT
#define MAX_VALUE 255
#define THRESHOLD 50

int main(int argc, char *argv[]) {
    srand(time(NULL));
    int image[NUM_PIXELS];
    int watermark[NUM_PIXELS];
    int watermarked_image[NUM_PIXELS];

    // Generate random image
    for (int i = 0; i < NUM_PIXELS; i++) {
        image[i] = rand() % MAX_VALUE;
    }

    // Generate random watermark
    for (int i = 0; i < NUM_PIXELS; i++) {
        watermark[i] = rand() % MAX_VALUE;
    }

    // Embed watermark into image
    for (int i = 0; i < NUM_PIXELS; i++) {
        if (image[i] >= THRESHOLD) {
            watermarked_image[i] = watermark[i];
        } else {
            watermarked_image[i] = image[i];
        }
    }

    // Save watermarked image to file
    FILE *fp = fopen("watermarked_image.bmp", "wb");
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    fprintf(fp, "BM\n");
    fprintf(fp, "%d %d 0 0 %d 0 0 0\n", WIDTH, HEIGHT, 54);
    for (int i = 0; i < NUM_PIXELS; i++) {
        fprintf(fp, "%c", (char)watermarked_image[i]);
    }

    fclose(fp);

    printf("Watermarking completed successfully!\n");
    return 0;
}