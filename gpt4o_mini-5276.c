//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10

uint8_t original_image[HEIGHT][WIDTH] = {
    {255, 255, 255, 255, 255, 255, 255, 255, 255, 255},
    {255, 200, 200, 200, 255, 255, 255, 255, 255, 255},
    {255, 200, 200, 200, 255, 255, 255, 255, 255, 255},
    {255, 200, 200, 200, 255, 255, 255, 255, 255, 255},
    {255, 200, 200, 200, 255, 255, 255, 255, 255, 255},
    {255, 255, 255, 255, 255, 255, 255, 255, 255, 255},
    {255, 255, 255, 255, 255, 255, 255, 255, 255, 255},
    {255, 255, 255, 255, 255, 255, 255, 255, 255, 255},
    {255, 255, 255, 255, 255, 255, 255, 255, 255, 255},
    {255, 255, 255, 255, 255, 255, 255, 255, 255, 255},
};

uint8_t watermark[3][3] = {
    {0, 0, 0},
    {0, 255, 0},
    {0, 0, 0}
};

// Function to display the image
void display_image(uint8_t image[HEIGHT][WIDTH]) {
    printf("Image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (image[i][j] == 255)
                printf("█");
            else
                printf("░");
        }
        printf("\n");
    }
}

// Function to embed a watermark into the original image
void embed_watermark(uint8_t original[HEIGHT][WIDTH], uint8_t wm[3][3], int start_row, int start_col) {
    printf("Embedding watermark...\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (start_row + i < HEIGHT && start_col + j < WIDTH) {
                // Simple strategy - making the pixel darker for watermark
                if (wm[i][j] == 255) {
                    original[start_row + i][start_col + j] -= 50; // Lower pixel value for the watermark
                }
            }
        }
    }
}

// Function to extract the watermark from the watermarked image
void extract_watermark(uint8_t original[HEIGHT][WIDTH], uint8_t extracted[3][3], int start_row, int start_col) {
    printf("Extracting watermark...\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (start_row + i < HEIGHT && start_col + j < WIDTH) {
                // Set watermark pixel based on original Image value
                extracted[i][j] = original[start_row + i][start_col + j] < 255 ? 255 : 0;
            }
        }
    }
}

int main() {
    printf("Welcome to the Digital Watermarking Adventure!\n");
    
    display_image(original_image);
    
    embed_watermark(original_image, watermark, 1, 1);
    
    printf("\nOriginal image after embedding watermark:\n");
    display_image(original_image);

    uint8_t extracted_watermark[3][3];
    extract_watermark(original_image, extracted_watermark, 1, 1);
    
    printf("\nExtracted Watermark:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", extracted_watermark[i][j]);
        }
        printf("\n");
    }

    printf("Digital Watermarking Adventure Completed!\n");

    return 0;
}