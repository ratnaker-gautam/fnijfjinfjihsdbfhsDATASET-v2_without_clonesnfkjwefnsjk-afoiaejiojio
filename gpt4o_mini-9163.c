//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 5
#define HEIGHT 5

// Function to embed a watermark into the image
void embed_watermark(int image[HEIGHT][WIDTH], const char *watermark) {
    int watermark_len = strlen(watermark);
    for(int i = 0; i < watermark_len && i < HEIGHT * WIDTH; i++) {
        int row = i / WIDTH;
        int col = i % WIDTH;
        
        // Embed watermark character as pixel intensity modification
        // Assuming pixel intensity ranges from 0-255 for the sake of this example
        image[row][col] += (watermark[i] % 10); // Simple modification
    }
}

// Function to extract the watermark from the image
void extract_watermark(int image[HEIGHT][WIDTH], char *watermark) {
    for(int i = 0; i < HEIGHT * WIDTH; i++) {
        int row = i / WIDTH;
        int col = i % WIDTH;

        // Extract the watermark character based on pixel intensity modification
        watermark[i] = (image[row][col] % 10) + '0'; // Converting integer to char
        if (i >= strlen(watermark)) {
            watermark[i] = '\0';  // Ensure null-termination
            break;
        }
    }
}

// Function to print the image matrix
void print_image(int image[HEIGHT][WIDTH]) {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            printf("%3d ", image[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize an example image represented by an intensity matrix
    int image[HEIGHT][WIDTH] = {
        {100, 100, 100, 100, 100},
        {100, 100, 100, 100, 100},
        {100, 100, 100, 100, 100},
        {100, 100, 100, 100, 100},
        {100, 100, 100, 100, 100}
    };
    
    // Watermark to embed
    const char *watermark = "HELLO";
    char extracted_watermark[HEIGHT * WIDTH + 1] = {0};

    printf("Original Image:\n");
    print_image(image);

    // Embed the watermark into the image
    embed_watermark(image, watermark);
    
    printf("\nImage after embedding watermark:\n");
    print_image(image);
    
    // Extract the watermark from the image
    extract_watermark(image, extracted_watermark);

    printf("\nExtracted Watermark: %s\n", extracted_watermark);
    
    return 0;
}