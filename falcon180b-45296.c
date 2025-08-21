//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

#define WATERMARK_SIZE 100
#define IMAGE_SIZE 512
#define PIXEL_VALUE_RANGE 256

// Function to generate a random watermark
void generate_watermark(unsigned char watermark[WATERMARK_SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        watermark[i] = rand() % PIXEL_VALUE_RANGE;
    }
}

// Function to embed the watermark into the image
void embed_watermark(unsigned char image[IMAGE_SIZE], unsigned char watermark[WATERMARK_SIZE]) {
    for (int i = 0; i < IMAGE_SIZE; i++) {
        if (i % WATERMARK_SIZE == 0 && i!= 0) {
            for (int j = 0; j < WATERMARK_SIZE; j++) {
                image[i - j] += watermark[j];
            }
        }
    }
}

// Function to extract the watermark from the image
void extract_watermark(unsigned char image[IMAGE_SIZE], unsigned char watermark[WATERMARK_SIZE]) {
    for (int i = 0; i < IMAGE_SIZE; i++) {
        if (i % WATERMARK_SIZE == 0 && i!= 0) {
            for (int j = 0; j < WATERMARK_SIZE; j++) {
                watermark[j] += image[i - j];
            }
        }
    }
}

int main() {
    // Generate a random watermark
    unsigned char watermark[WATERMARK_SIZE];
    generate_watermark(watermark);

    // Embed the watermark into an image
    unsigned char image[IMAGE_SIZE];
    for (int i = 0; i < IMAGE_SIZE; i++) {
        image[i] = rand() % PIXEL_VALUE_RANGE;
    }
    embed_watermark(image, watermark);

    // Extract the watermark from the image
    unsigned char extracted_watermark[WATERMARK_SIZE];
    extract_watermark(image, extracted_watermark);

    // Compare the original and extracted watermarks
    int match_count = 0;
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        if (watermark[i] == extracted_watermark[i]) {
            match_count++;
        }
    }

    if (match_count == WATERMARK_SIZE) {
        printf("Watermark extracted successfully!\n");
    } else {
        printf("Watermark extraction failed.\n");
    }

    return 0;
}