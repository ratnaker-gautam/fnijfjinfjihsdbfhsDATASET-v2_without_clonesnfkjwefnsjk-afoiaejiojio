//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define WIDTH 1024
#define HEIGHT 768
#define MAX_WATERMARK_SIZE 100

// Generate random watermark
void generate_watermark(int *watermark, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        watermark[i] = rand() % 256;
    }
}

// Embeds the watermark into the image
void embed_watermark(unsigned char *image, int *watermark, int size) {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            int index = y * WIDTH + x;
            int value = image[index];
            value += watermark[x % size] - 128;
            if (value < 0) {
                value = 0;
            } else if (value > 255) {
                value = 255;
            }
            image[index] = value;
        }
    }
}

// Extracts the watermark from the image
int extract_watermark(unsigned char *image, int size) {
    int x, y, sum = 0;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            int index = y * WIDTH + x;
            sum += image[index] - 128;
        }
    }
    return sum / (WIDTH * HEIGHT);
}

// Main function
int main() {
    int watermark[MAX_WATERMARK_SIZE];
    generate_watermark(watermark, 10);

    unsigned char image[WIDTH * HEIGHT];
    memset(image, 0, WIDTH * HEIGHT);

    // Embed the watermark
    embed_watermark(image, watermark, 10);

    // Save the watermarked image to a file
    FILE *fp = fopen("watermarked_image.bmp", "wb");
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }
    fwrite(image, sizeof(unsigned char), WIDTH * HEIGHT, fp);
    fclose(fp);

    // Extract the watermark from the watermarked image
    int extracted_watermark = extract_watermark(image, 10);
    printf("Extracted watermark: %d\n", extracted_watermark);

    return 0;
}