//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 10
#define HEIGHT 10
#define WATERMARK_HEIGHT 3
#define WATERMARK_WIDTH 3

// Function to create a dummy grayscale image
void create_image(int image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = (i + j) % 256; // simple gradient
        }
    }
}

// Function to print the image
void print_image(int image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%3d ", image[i][j]);
        }
        printf("\n");
    }
}

// Function to embed a watermark into the image
void embed_watermark(int image[HEIGHT][WIDTH], int watermark[WATERMARK_HEIGHT][WATERMARK_WIDTH], int start_row, int start_col) {
    for (int i = 0; i < WATERMARK_HEIGHT; i++) {
        for (int j = 0; j < WATERMARK_WIDTH; j++) {
            if (watermark[i][j] == 1) {
                image[start_row + i][start_col + j] |= 1; // embed watermark (LSB)
            }
        }
    }
}

// Function to extract the watermark from the image
void extract_watermark(int image[HEIGHT][WIDTH], int watermark[WATERMARK_HEIGHT][WATERMARK_WIDTH], int start_row, int start_col) {
    for (int i = 0; i < WATERMARK_HEIGHT; i++) {
        for (int j = 0; j < WATERMARK_WIDTH; j++) {
            if (image[start_row + i][start_col + j] & 1) {
                watermark[i][j] = 1; // extracted watermark bits
            } else {
                watermark[i][j] = 0;
            }
        }
    }
}

int main() {
    int image[HEIGHT][WIDTH];
    int watermark[WATERMARK_HEIGHT][WATERMARK_WIDTH] = {
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1}
    };
    int extracted_watermark[WATERMARK_HEIGHT][WATERMARK_WIDTH] = {0};

    // Create a dummy image
    create_image(image);

    printf("Original Image:\n");
    print_image(image);

    // Embed watermark in image
    embed_watermark(image, watermark, 2, 2);
    
    printf("\nImage After Embedding Watermark:\n");
    print_image(image);

    // Extract watermark from image
    extract_watermark(image, extracted_watermark, 2, 2);
    
    printf("\nExtracted Watermark:\n");
    for (int i = 0; i < WATERMARK_HEIGHT; i++) {
        for (int j = 0; j < WATERMARK_WIDTH; j++) {
            printf("%d ", extracted_watermark[i][j]);
        }
        printf("\n");
    }

    return 0;
}