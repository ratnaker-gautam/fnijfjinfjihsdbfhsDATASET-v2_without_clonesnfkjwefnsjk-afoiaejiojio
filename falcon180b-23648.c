//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_VALUE 255

// Define the watermark image
unsigned char watermark[WIDTH * HEIGHT];

// Define the host image
unsigned char host[WIDTH * HEIGHT];

// Define the watermarked image
unsigned char watermarked[WIDTH * HEIGHT];

// Define the watermarking function
void watermarking(unsigned char *host, unsigned char *watermark) {
    // Initialize the watermarked image
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        watermarked[i] = host[i];
    }

    // Embed the watermark
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int index = i * HEIGHT + j;

            // Calculate the intensity of the host image pixel
            int intensity = abs(host[index] - MAX_VALUE);

            // Calculate the intensity of the watermark pixel
            int watermarkIntensity = abs(watermark[index] - MAX_VALUE);

            // Calculate the new intensity of the watermarked pixel
            int newIntensity = (intensity * (MAX_VALUE - watermarkIntensity) + watermarkIntensity) / MAX_VALUE;

            // Set the new intensity of the watermarked pixel
            watermarked[index] = newIntensity;
        }
    }
}

int main() {
    // Initialize the host image
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        host[i] = rand() % MAX_VALUE;
    }

    // Initialize the watermark image
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        watermark[i] = rand() % MAX_VALUE;
    }

    // Watermark the host image
    watermarking(host, watermark);

    // Save the watermarked image
    FILE *fp = fopen("watermarked.bmp", "wb");
    if (fp == NULL) {
        printf("Error: Could not open output file.\n");
        return 1;
    }

    fwrite(watermarked, sizeof(unsigned char), WIDTH * HEIGHT, fp);

    fclose(fp);

    printf("Watermarking completed successfully.\n");

    return 0;
}