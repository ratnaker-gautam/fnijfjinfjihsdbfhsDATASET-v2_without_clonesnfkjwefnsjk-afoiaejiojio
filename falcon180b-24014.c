//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Function to generate random values for watermark
void random_watermark(int *watermark, int watermark_size) {
    srand(time(NULL));
    for (int i = 0; i < watermark_size; i++) {
        watermark[i] = rand() % 256;
    }
}

// Function to embed watermark into image
void embed_watermark(int *image, int image_size, int *watermark, int watermark_size) {
    for (int i = 0; i < image_size; i++) {
        int index = i % watermark_size;
        image[i] += watermark[index];
    }
}

// Function to extract watermark from image
int extract_watermark(int *image, int image_size, int *watermark, int watermark_size) {
    int sum = 0;
    for (int i = 0; i < image_size; i++) {
        sum += image[i];
    }
    for (int i = 0; i < watermark_size; i++) {
        watermark[i] = sum % 256;
        sum /= 256;
    }
    return 0;
}

int main() {
    int image_size = 1000;
    int watermark_size = 50;
    int image[image_size];
    int watermark[watermark_size];

    // Generate random image
    for (int i = 0; i < image_size; i++) {
        image[i] = rand() % 256;
    }

    // Generate random watermark
    random_watermark(watermark, watermark_size);

    // Embed watermark into image
    embed_watermark(image, image_size, watermark, watermark_size);

    // Extract watermark from image
    int extracted_watermark[watermark_size];
    extract_watermark(image, image_size, extracted_watermark, watermark_size);

    // Compare original and extracted watermarks
    int diff = 0;
    for (int i = 0; i < watermark_size; i++) {
        diff += abs(watermark[i] - extracted_watermark[i]);
    }

    // Print results
    if (diff == 0) {
        printf("Watermark successfully extracted!\n");
    } else {
        printf("Watermark extraction failed.\n");
    }

    return 0;
}