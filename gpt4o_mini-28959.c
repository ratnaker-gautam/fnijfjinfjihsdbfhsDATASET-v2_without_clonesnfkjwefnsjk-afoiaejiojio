//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100
#define WATERMARK_SIZE 6
#define IMAGE_FILE "image.ppm"

void embed_watermark(unsigned char image[MAX_HEIGHT][MAX_WIDTH][3], const char* watermark, int width, int height) {
    int x, y;
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        // Calculate position to embed the watermark into the image
        x = (i % width);
        y = (i / width);
        
        if (x < width && y < height) {
            // Embed watermark character into Least Significant Bit of Blue channel
            image[y][x][2] = (image[y][x][2] & 0xFE) | ((watermark[i] >> 0) & 0x01);
        }
    }
}

void extract_watermark(unsigned char image[MAX_HEIGHT][MAX_WIDTH][3], char* watermark, int width, int height) {
    int x, y;
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        // Calculate position where watermark is embedded
        x = (i % width);
        y = (i / width);
        
        if (x < width && y < height) {
            // Extract watermark character from Least Significant Bit of Blue channel
            watermark[i] = (image[y][x][2] & 0x01) ? (watermark[i] | (1 << (i % 8))) : watermark[i];
        }
    }
}

void print_image(unsigned char image[MAX_HEIGHT][MAX_WIDTH][3], int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            printf("(%d, %d, %d) ", image[y][x][0], image[y][x][1], image[y][x][2]);
        }
        printf("\n");
    }
}

void create_image(unsigned char image[MAX_HEIGHT][MAX_WIDTH][3], int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Initialize image with white pixels
            image[y][x][0] = 255; // Red
            image[y][x][1] = 255; // Green
            image[y][x][2] = 255; // Blue
        }
    }
}

void save_image(const char* filename, unsigned char image[MAX_HEIGHT][MAX_WIDTH][3], int width, int height) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        perror("Could not open file to save");
        exit(EXIT_FAILURE);
    }
    
    fprintf(file, "P6\n%d %d\n255\n", width, height);
    fwrite(image, width * height * 3, 1, file);
    fclose(file);
}

int main() {
    unsigned char image[MAX_HEIGHT][MAX_WIDTH][3];
    char watermark[WATERMARK_SIZE] = {'R', 'o', 'm', 'e', 'o', '\0'};
    char extracted[WATERMARK_SIZE] = {0};

    int width = 10, height = 10;
    
    // Create the image
    create_image(image, width, height);
    
    // Print the original image
    printf("Original Image:\n");
    print_image(image, width, height);
    
    // Embed the watermark into the image
    embed_watermark(image, watermark, width, height);
    
    // Save the image with watermark
    save_image(IMAGE_FILE, image, width, height);
    
    // Extract the watermark
    extract_watermark(image, extracted, width, height);
    
    // Print variables to display the extracted watermark
    printf("Extracted Watermark: %s\n", extracted);
    
    // Show the watermarked image
    printf("Watermarked Image:\n");
    print_image(image, width, height);
    
    return 0;
}