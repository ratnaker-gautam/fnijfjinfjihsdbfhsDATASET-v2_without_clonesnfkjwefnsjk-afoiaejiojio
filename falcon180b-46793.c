//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

// Function to generate watermark
void generate_watermark(unsigned char *watermark) {
    int i;
    for (i = 0; i < 8; i++) {
        *watermark++ = rand() % 256;
    }
}

// Function to embed watermark
void embed_watermark(unsigned char *image, unsigned char *watermark) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i += 8) {
        memcpy(image + i, watermark, 8);
    }
}

// Function to extract watermark
int extract_watermark(unsigned char *image, unsigned char *watermark) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i += 8) {
        if (memcmp(image + i, watermark, 8) == 0) {
            return 1;
        }
    }
    return 0;
}

int main() {
    unsigned char image[MAX_SIZE];
    unsigned char watermark[8];

    // Generate watermark
    generate_watermark(watermark);

    // Embed watermark
    memset(image, 0, MAX_SIZE);
    embed_watermark(image, watermark);

    // Save image to file
    FILE *fp = fopen("image.bmp", "wb");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }
    fwrite(image, 1, MAX_SIZE, fp);
    fclose(fp);

    // Extract watermark
    unsigned char extracted_watermark[8];
    if (extract_watermark(image, extracted_watermark)) {
        printf("Watermark extracted successfully.\n");
    } else {
        printf("Watermark not found.\n");
    }

    return 0;
}