//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WATERMARK_SIZE 32
#define IMAGE_SIZE 512

// Function to generate watermark
void generate_watermark(char* watermark) {
    char ch;
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        ch = rand() % 26 + 'a';
        watermark[i] = ch;
    }
}

// Function to embed watermark in image
void embed_watermark(char* image, char* watermark) {
    for (int i = 0; i < IMAGE_SIZE; i++) {
        if (i % WATERMARK_SIZE == 0) {
            image[i] = watermark[0];
        } else {
            image[i] = image[i] + watermark[i % WATERMARK_SIZE];
        }
    }
}

// Function to extract watermark from image
void extract_watermark(char* image, char* watermark) {
    for (int i = 0; i < IMAGE_SIZE; i++) {
        if (i % WATERMARK_SIZE == 0) {
            watermark[0] = image[i];
        } else {
            watermark[i % WATERMARK_SIZE] = image[i] - watermark[0];
        }
    }
}

int main() {
    char image[IMAGE_SIZE];
    char watermark[WATERMARK_SIZE];

    // Generate watermark
    generate_watermark(watermark);

    // Embed watermark in image
    for (int i = 0; i < IMAGE_SIZE; i++) {
        image[i] = rand() % 26 + 'a';
    }
    embed_watermark(image, watermark);

    // Extract watermark from image
    char extracted_watermark[WATERMARK_SIZE];
    extract_watermark(image, extracted_watermark);

    // Compare original and extracted watermarks
    int match = 1;
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        if (watermark[i]!= extracted_watermark[i]) {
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