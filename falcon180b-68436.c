//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 1024
#define HEIGHT 768

// Watermark image
unsigned char watermark[WIDTH][HEIGHT];

// Host image
unsigned char host[WIDTH][HEIGHT];

// Watermarking function
void watermarking(unsigned char watermark[WIDTH][HEIGHT], unsigned char host[WIDTH][HEIGHT]) {
    int i, j, k;
    double alpha;

    // Embedding strength
    alpha = 0.5;

    // Embedding the watermark
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            for (k = 0; k < 3; k++) {
                host[i][j] += alpha * watermark[i][j] * (1 - alpha) * host[i][j];
            }
        }
    }
}

// Main function
int main() {
    // Reading the host image
    FILE *fp = fopen("host.bmp", "rb");
    if (fp == NULL) {
        printf("Error reading host image!\n");
        exit(1);
    }
    fread(host, sizeof(unsigned char), WIDTH * HEIGHT * 3, fp);
    fclose(fp);

    // Reading the watermark image
    fp = fopen("watermark.bmp", "rb");
    if (fp == NULL) {
        printf("Error reading watermark image!\n");
        exit(1);
    }
    fread(watermark, sizeof(unsigned char), WIDTH * HEIGHT * 3, fp);
    fclose(fp);

    // Watermarking the host image
    watermarking(watermark, host);

    // Saving the watermarked image
    fp = fopen("watermarked.bmp", "wb");
    if (fp == NULL) {
        printf("Error saving watermarked image!\n");
        exit(1);
    }
    fwrite(host, sizeof(unsigned char), WIDTH * HEIGHT * 3, fp);
    fclose(fp);

    return 0;
}