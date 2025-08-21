//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10

// Function to embed watermark into the image
void embedWatermark(int image[HEIGHT][WIDTH], int watermark[HEIGHT][WIDTH]) {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            // Embed watermark by modifying every alternate pixel
            if((i + j) % 2 == 0) {
                image[i][j] = (image[i][j] + watermark[i][j]) % 256; // Simple addition for embedding
            }
        }
    }
}

// Function to extract watermark from the image
void extractWatermark(int image[HEIGHT][WIDTH], int watermark[HEIGHT][WIDTH]) {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            // Extract watermark from every alternate pixel
            if((i + j) % 2 == 0) {
                watermark[i][j] = (image[i][j] - 127) % 256; // Retrieve watermark
            } else {
                watermark[i][j] = 0; // Non-watermark pixels are set to 0
            }
        }
    }
}

// Function to print the image and watermark
void printArray(int array[HEIGHT][WIDTH]) {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            printf("%3d ", array[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Original image represented as a 2D pixel array
    int image[HEIGHT][WIDTH] = {
        {100, 120, 130, 140, 150, 160, 170, 180, 190, 200},
        {110, 121, 131, 141, 151, 161, 171, 181, 191, 201},
        {120, 122, 132, 142, 152, 162, 172, 182, 192, 202},
        {130, 123, 133, 143, 153, 163, 173, 183, 193, 203},
        {140, 124, 134, 144, 154, 164, 174, 184, 194, 204},
        {150, 125, 135, 145, 155, 165, 175, 185, 195, 205},
        {160, 126, 136, 146, 156, 166, 176, 186, 196, 206},
        {170, 127, 137, 147, 157, 167, 177, 187, 197, 207},
        {180, 128, 138, 148, 158, 168, 178, 188, 198, 208},
        {190, 129, 139, 149, 159, 169, 179, 189, 199, 209}
    };

    // Watermark to be embedded
    int watermark[HEIGHT][WIDTH] = {
        {1, 0, 0, 1, 0, 0, 1, 0, 0, 1},
        {0, 1, 0, 0, 1, 0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0, 1, 0, 0, 1, 0},
        {1, 0, 0, 1, 0, 0, 1, 0, 0, 1},
        {0, 1, 0, 0, 1, 0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0, 1, 0, 0, 1, 0},
        {1, 0, 0, 1, 0, 0, 1, 0, 0, 1},
        {0, 1, 0, 0, 1, 0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0, 1, 0, 0, 1, 0},
        {1, 0, 0, 1, 0, 0, 1, 0, 0, 1}
    };

    // Display original image
    printf("Original Image:\n");
    printArray(image);
    
    // Embed the watermark
    embedWatermark(image, watermark);

    // Display image with watermark
    printf("\nImage after embedding the watermark:\n");
    printArray(image);
    
    // Prepare to extract the watermark
    int extractedWatermark[HEIGHT][WIDTH] = {0};
    
    // Extract the watermark
    extractWatermark(image, extractedWatermark);

    // Display the extracted watermark
    printf("\nExtracted Watermark:\n");
    printArray(extractedWatermark);

    return 0;
}