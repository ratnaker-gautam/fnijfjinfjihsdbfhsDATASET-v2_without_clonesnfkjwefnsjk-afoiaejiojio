//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define WATERMARK_SIZE 1024
#define WATERMARK_VALUE 0xdeadbeef

// Function to generate watermark
void generate_watermark(unsigned char* watermark) {
    srand(time(NULL));
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        watermark[i] = rand() % 256;
    }
}

// Function to embed watermark in image
void embed_watermark(unsigned char* image, int width, int height, unsigned char* watermark) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int index = (i * width + j) * 3;
            image[index] += watermark[j % WATERMARK_SIZE];
            image[index + 1] += watermark[j % WATERMARK_SIZE];
            image[index + 2] += watermark[j % WATERMARK_SIZE];
        }
    }
}

// Function to extract watermark from image
int extract_watermark(unsigned char* image, int width, int height, unsigned char* watermark) {
    int count = 0;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int index = (i * width + j) * 3;
            if (image[index] == WATERMARK_VALUE && image[index + 1] == WATERMARK_VALUE && image[index + 2] == WATERMARK_VALUE) {
                count++;
            }
        }
    }
    return count;
}

int main() {
    unsigned char image[100*100*3];
    unsigned char watermark[WATERMARK_SIZE];

    // Generate watermark
    generate_watermark(watermark);

    // Embed watermark in image
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            int index = (i * 100 + j) * 3;
            image[index] = i;
            image[index + 1] = j;
            image[index + 2] = 0;
        }
    }
    embed_watermark(image, 100, 100, watermark);

    // Extract watermark from image
    int count = extract_watermark(image, 100, 100, watermark);

    if (count == WATERMARK_SIZE) {
        printf("Watermark extracted successfully!\n");
    } else {
        printf("Watermark not found!\n");
    }

    return 0;
}