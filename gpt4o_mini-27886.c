//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IMAGE_ROWS 10
#define IMAGE_COLS 10
#define WATERMARK "WATERMARK"

char image[IMAGE_ROWS][IMAGE_COLS];

void initialize_image() {
    for (int i = 0; i < IMAGE_ROWS; i++) {
        for (int j = 0; j < IMAGE_COLS; j++) {
            image[i][j] = '.';
        }
    }
}

void print_image() {
    for (int i = 0; i < IMAGE_ROWS; i++) {
        for (int j = 0; j < IMAGE_COLS; j++) {
            putchar(image[i][j]);
        }
        putchar('\n');
    }
}

int embed_watermark(int row, int col, const char *watermark, int w_index) {
    if (w_index >= strlen(watermark)) {
        return 1; // Watermark has been fully embedded
    }
    if (row >= IMAGE_ROWS) {
        return 0; // Reached end of image
    }
    
    // Check if the current position is empty
    if (image[row][col] == '.') {
        image[row][col] = watermark[w_index]; // Embed watermark char
        // Try to proceed to the next char in the watermark
        if (embed_watermark(row, col + 1, watermark, w_index + 1)) {
            return 1; // Successfully embedded the watermark
        }
        image[row][col] = '.'; // Backtrack, clear the position
    }
    
    // Move to the next cell, go down a row if end of column reached
    if (col + 1 >= IMAGE_COLS) {
        return embed_watermark(row + 1, 0, watermark, w_index);
    } else {
        return embed_watermark(row, col + 1, watermark, w_index);
    }
}

int main() {
    initialize_image();
    printf("Initial Image:\n");
    print_image();
    
    if (embed_watermark(0, 0, WATERMARK, 0)) {
        printf("\nWatermark Embedded Successfully!\n");
    } else {
        printf("\nFailed to Embed Watermark.\n");
    }
    
    printf("\nImage After Watermarking:\n");
    print_image();
    
    return 0;
}