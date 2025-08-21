//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define WATERMARK_SIZE 100

// Function to generate a random watermark
void generate_watermark(unsigned char watermark[WATERMARK_SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        watermark[i] = rand() % 256;
    }
}

// Function to embed the watermark in the image
void embed_watermark(unsigned char image[WATERMARK_SIZE][WATERMARK_SIZE], unsigned char watermark[WATERMARK_SIZE]) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            int index = i * WATERMARK_SIZE + j;
            image[i][j] = (image[i][j] + watermark[index]) % 256;
        }
    }
}

// Function to extract the watermark from the image
void extract_watermark(unsigned char image[WATERMARK_SIZE][WATERMARK_SIZE], unsigned char watermark[WATERMARK_SIZE]) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            int index = i * WATERMARK_SIZE + j;
            watermark[index] = (watermark[index] - image[i][j]) % 256;
        }
    }
}

int main() {
    unsigned char watermark[WATERMARK_SIZE];
    generate_watermark(watermark);

    unsigned char image[WATERMARK_SIZE][WATERMARK_SIZE];
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            image[i][j] = rand() % 256;
        }
    }

    embed_watermark(image, watermark);

    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    extract_watermark(image, watermark);

    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            printf("%d ", watermark[i * WATERMARK_SIZE + j]);
        }
        printf("\n");
    }

    return 0;
}