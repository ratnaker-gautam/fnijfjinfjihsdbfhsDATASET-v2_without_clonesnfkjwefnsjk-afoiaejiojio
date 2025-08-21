//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 8
#define HEIGHT 8

// Function to print the image
void print_image(int image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%2d ", image[i][j]);
        }
        printf("\n");
    }
}

// Function to embed watermark
void embed_watermark(int image[HEIGHT][WIDTH], int watermark[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Embedding the watermark by modifying the least significant bit
            // of image pixels
            if (watermark[i][j] > 0) {
                image[i][j] |= 1; // Set LSB to 1
            } else {
                image[i][j] &= ~1; // Set LSB to 0
            }
        }
    }
}

// Function to extract watermark
void extract_watermark(int image[HEIGHT][WIDTH], int watermark[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Extract the LSB to recover the watermark
            watermark[i][j] = image[i][j] & 1;
        }
    }
}

int main() {
    int image[HEIGHT][WIDTH] = {
        {255, 128, 64, 32, 16, 8, 4, 2},
        {1, 1, 0, 0, 1, 1, 0, 0},
        {2, 2, 2, 2, 2, 2, 2, 2},
        {1, 1, 1, 1, 1, 1, 1, 1},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {1, 2, 1, 2, 1, 2, 1, 2},
        {3, 3, 3, 3, 3, 3, 3, 3},
        {255, 255, 255, 255, 255, 255, 255, 255}
    };
    
    int watermark[HEIGHT][WIDTH] = {
        {1, 1, 1, 1, 1, 0, 0, 0},
        {0, 0, 1, 1, 1, 1, 1, 1},
        {0, 0, 0, 0, 1, 1, 0, 0},
        {0, 1, 1, 1, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 1, 1, 1},
        {0, 1, 2, 3, 2, 1, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 1},
        {0, 0, 0, 0, 0, 0, 0, 0}
    };
    
    printf("Original Image:\n");
    print_image(image);
    
    embed_watermark(image, watermark);
    
    printf("\nImage after embedding watermark:\n");
    print_image(image);
    
    int extracted_watermark[HEIGHT][WIDTH] = {0};
    extract_watermark(image, extracted_watermark);
    
    printf("\nExtracted Watermark:\n");
    print_image(extracted_watermark);

    return 0;
}