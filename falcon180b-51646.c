//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <time.h>

#define WATERMARK_SIZE 32
#define WATERMARK_BITS 4
#define WATERMARK_VALUE 0x7
#define MAX_IMAGE_SIZE 10000

// Function to generate random watermark
void generate_watermark(unsigned char watermark[WATERMARK_SIZE]) {
    srand(time(NULL));
    for(int i=0; i<WATERMARK_SIZE; i++) {
        watermark[i] = rand() % 256;
    }
}

// Function to embed watermark in image
void embed_watermark(unsigned char image[MAX_IMAGE_SIZE], unsigned char watermark[WATERMARK_SIZE], int watermark_pos) {
    for(int i=0; i<WATERMARK_SIZE; i++) {
        image[watermark_pos + i] = image[watermark_pos + i] ^ watermark[i];
    }
}

// Function to extract watermark from image
bool extract_watermark(unsigned char image[MAX_IMAGE_SIZE], unsigned char watermark[WATERMARK_SIZE], int watermark_pos) {
    for(int i=0; i<WATERMARK_SIZE; i++) {
        if(image[watermark_pos + i]!= watermark[i]) {
            return false;
        }
    }
    return true;
}

int main() {
    // Generate random watermark
    unsigned char watermark[WATERMARK_SIZE];
    generate_watermark(watermark);

    // Generate random image
    unsigned char image[MAX_IMAGE_SIZE];
    for(int i=0; i<MAX_IMAGE_SIZE; i++) {
        image[i] = rand() % 256;
    }

    // Embed watermark in image
    int watermark_pos = rand() % MAX_IMAGE_SIZE;
    embed_watermark(image, watermark, watermark_pos);

    // Extract watermark from image
    bool extracted_watermark = extract_watermark(image, watermark, watermark_pos);

    if(extracted_watermark) {
        printf("Watermark extracted successfully!\n");
    } else {
        printf("Watermark extraction failed!\n");
    }

    return 0;
}