//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define IMAGE_SIZE 512
#define WATERMARK_SIZE 64

unsigned char image[IMAGE_SIZE][IMAGE_SIZE];
unsigned char watermark[WATERMARK_SIZE][WATERMARK_SIZE];

void embed_watermark() {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            if (watermark[i][j]) {
                // Embed the watermark bit in the least significant bit of the image pixel
                image[i + IMAGE_SIZE / 2][j + IMAGE_SIZE / 2] |= 1;
            }
        }
    }
}

void extract_watermark() {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            // Extract the watermark bit from the least significant bit of the image pixel
            watermark[i][j] = image[i + IMAGE_SIZE / 2][j + IMAGE_SIZE / 2] & 1;
        }
    }
}

void print_image() {
    for (int i = 0; i < IMAGE_SIZE; i++) {
        for (int j = 0; j < IMAGE_SIZE; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }
}

void print_watermark() {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            printf("%d ", watermark[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Generate a random image
    for (int i = 0; i < IMAGE_SIZE; i++) {
        for (int j = 0; j < IMAGE_SIZE; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Generate a random watermark
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            watermark[i][j] = rand() % 2;
        }
    }

    // Embed the watermark in the image
    embed_watermark();

    // Extract the watermark from the image
    extract_watermark();

    // Print the image and the extracted watermark
    print_image();
    print_watermark();

    return 0;
}