//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WATERMARK_SIZE 64
#define IMAGE_SIZE 512
#define THRESHOLD 0.5

// Function to generate a random watermark
void generate_watermark(double watermark[WATERMARK_SIZE]) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        watermark[i] = rand() % 256;
    }
}

// Function to embed the watermark into the image
void embed_watermark(double watermark[WATERMARK_SIZE], double image[IMAGE_SIZE]) {
    for (int i = 0; i < IMAGE_SIZE; i++) {
        image[i] += watermark[i % WATERMARK_SIZE] * THRESHOLD;
    }
}

// Function to extract the watermark from the image
void extract_watermark(double image[IMAGE_SIZE], double watermark[WATERMARK_SIZE]) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        watermark[i] = 0;
    }
    
    for (int i = 0; i < IMAGE_SIZE; i++) {
        watermark[i % WATERMARK_SIZE] += image[i] / THRESHOLD;
    }
}

// Function to check if the extracted watermark is valid
int is_valid_watermark(double watermark[WATERMARK_SIZE]) {
    int count = 0;
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        if (watermark[i] > THRESHOLD) {
            count++;
        }
    }
    
    return count == WATERMARK_SIZE;
}

int main() {
    double watermark[WATERMARK_SIZE];
    generate_watermark(watermark);
    
    double image[IMAGE_SIZE];
    for (int i = 0; i < IMAGE_SIZE; i++) {
        image[i] = rand() % 256;
    }
    
    embed_watermark(watermark, image);
    
    double extracted_watermark[WATERMARK_SIZE];
    extract_watermark(image, extracted_watermark);
    
    if (is_valid_watermark(extracted_watermark)) {
        printf("Watermark extracted successfully!\n");
    } else {
        printf("Watermark extraction failed.\n");
    }
    
    return 0;
}