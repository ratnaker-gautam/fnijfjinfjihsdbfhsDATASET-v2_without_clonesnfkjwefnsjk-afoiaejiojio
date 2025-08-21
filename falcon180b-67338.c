//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WATERMARK_SIZE 10000 // size of watermark
#define WATERMARK_VALUE 0.5 // value of the watermark
#define WATERMARK_THRESHOLD 0.1 // threshold for watermark detection

// Function to generate watermark
void generate_watermark(double* watermark, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        watermark[i] = rand() % 2? WATERMARK_VALUE : -WATERMARK_VALUE;
    }
}

// Function to add watermark to image
void add_watermark(double* image, double* watermark, int size) {
    for (int i = 0; i < size; i++) {
        image[i] += watermark[i];
    }
}

// Function to detect watermark in image
int detect_watermark(double* image, double* watermark, int size) {
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (abs(image[i] - watermark[i]) < WATERMARK_THRESHOLD) {
            count++;
        }
    }
    return count > size / 2? 1 : 0; // watermark detected if more than half of the values are within the threshold
}

int main() {
    double image[WATERMARK_SIZE];
    double watermark[WATERMARK_SIZE];

    // Generate image and watermark
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        image[i] = rand() % 2? 1 : -1;
    }
    generate_watermark(watermark, WATERMARK_SIZE);

    // Add watermark to image
    add_watermark(image, watermark, WATERMARK_SIZE);

    // Detect watermark in image
    int detected = detect_watermark(image, watermark, WATERMARK_SIZE);

    if (detected) {
        printf("Watermark detected!\n");
    } else {
        printf("Watermark not detected.\n");
    }

    return 0;
}