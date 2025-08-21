//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define WIDTH 512
#define HEIGHT 512
#define NUM_PIXELS (WIDTH * HEIGHT)

// Define the watermark data
#define WATERMARK_DATA "My watermark"
#define WATERMARK_SIZE (sizeof(WATERMARK_DATA) - 1)

// Define the threshold for detecting the watermark
#define THRESHOLD 0.5

// Define the maximum number of iterations for the watermark detection algorithm
#define MAX_ITERATIONS 1000

// Define the maximum number of attempts for the watermark detection algorithm
#define MAX_ATTEMPTS 1000

int main() {
    // Generate a random image
    int image[NUM_PIXELS];
    for (int i = 0; i < NUM_PIXELS; i++) {
        image[i] = rand() % 256;
    }

    // Embed the watermark in the image
    int watermark_index = rand() % NUM_PIXELS;
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        image[watermark_index + i] = (image[watermark_index + i] + WATERMARK_DATA[i]) % 256;
    }

    // Save the watermarked image to a file
    FILE *fp = fopen("watermarked_image.bmp", "wb");
    if (fp == NULL) {
        printf("Error: could not open file watermarked_image.bmp.\n");
        exit(1);
    }
    fprintf(fp, "BM\n");
    fprintf(fp, "%d 0 0 0\n", 54 + WIDTH * HEIGHT);
    fwrite(image, sizeof(int), NUM_PIXELS, fp);
    fclose(fp);

    // Detect the watermark in the watermarked image
    int detected_watermark = 0;
    int attempts = 0;
    while (!detected_watermark && attempts < MAX_ATTEMPTS) {
        attempts++;
        int *watermark = (int *) malloc(WATERMARK_SIZE * sizeof(int));
        int watermark_offset = (rand() % (WIDTH - WATERMARK_SIZE)) + 1;
        for (int i = 0; i < WATERMARK_SIZE; i++) {
            watermark[i] = (image[(watermark_index + i) % NUM_PIXELS] + WATERMARK_DATA[i]) % 256;
        }
        for (int i = 0; i < WATERMARK_SIZE; i++) {
            int sum = 0;
            for (int j = 0; j < WATERMARK_SIZE; j++) {
                sum += abs(image[(i + watermark_offset + j) % NUM_PIXELS] - watermark[j]);
            }
            if (sum < THRESHOLD * WATERMARK_SIZE) {
                detected_watermark = 1;
                break;
            }
        }
        free(watermark);
    }

    if (detected_watermark) {
        printf("Watermark detected!\n");
    } else {
        printf("Watermark not detected.\n");
    }

    return 0;
}