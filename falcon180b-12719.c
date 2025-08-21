//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_VALUE 255
#define THRESHOLD 50

int main(int argc, char **argv) {
    srand(time(NULL));

    int watermark[WIDTH][HEIGHT];
    int image[WIDTH][HEIGHT];
    int diff[WIDTH][HEIGHT];

    // Generate random watermark
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            watermark[i][j] = rand() % MAX_VALUE;
        }
    }

    // Embed watermark into image
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j] = watermark[i][j] + rand() % THRESHOLD - THRESHOLD / 2;
        }
    }

    // Extract watermark from watermarked image
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            diff[i][j] = abs(image[i][j] - watermark[i][j]);
        }
    }

    // Save watermarked image and diff image
    FILE *fp1 = fopen("watermarked_image.bmp", "wb");
    FILE *fp2 = fopen("diff_image.bmp", "wb");

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            fputc(image[i][j], fp1);
            fputc(diff[i][j], fp2);
        }
    }

    fclose(fp1);
    fclose(fp2);

    return 0;
}