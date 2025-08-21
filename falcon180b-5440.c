//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_VALUE 255
#define THRESHOLD 0.05
#define KEY_SIZE 64

// Function to generate watermark
void generate_watermark(unsigned char watermark[KEY_SIZE]) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        watermark[i] = rand() % MAX_VALUE;
    }
}

// Function to embed watermark
void embed_watermark(unsigned char image[WIDTH * HEIGHT], unsigned char watermark[KEY_SIZE]) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (image[i * HEIGHT + j] > THRESHOLD) {
                image[i * HEIGHT + j] += watermark[j % KEY_SIZE];
            }
        }
    }
}

// Function to extract watermark
void extract_watermark(unsigned char image[WIDTH * HEIGHT], unsigned char watermark[KEY_SIZE]) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            watermark[j % KEY_SIZE] += image[i * HEIGHT + j] - THRESHOLD;
        }
    }
}

int main() {
    unsigned char image[WIDTH * HEIGHT];
    unsigned char watermark[KEY_SIZE];

    // Generate image
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        image[i] = rand() % MAX_VALUE;
    }

    // Generate watermark
    generate_watermark(watermark);

    // Embed watermark
    embed_watermark(image, watermark);

    // Extract watermark
    extract_watermark(image, watermark);

    // Compare watermarks
    int match = 1;
    for (int i = 0; i < KEY_SIZE; i++) {
        if (watermark[i]!= image[i]) {
            match = 0;
            break;
        }
    }

    if (match) {
        printf("Watermark found!\n");
    } else {
        printf("Watermark not found.\n");
    }

    return 0;
}