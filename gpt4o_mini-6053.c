//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

#define IMAGE_WIDTH 512
#define IMAGE_HEIGHT 512
#define WATERMARK_SIZE 64

// Function to embed watermark into the image
void embed_watermark(uint8_t image[IMAGE_HEIGHT][IMAGE_WIDTH][3],
                     uint8_t watermark[WATERMARK_SIZE][WATERMARK_SIZE][3],
                     int x_offset, int y_offset) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            if (i + y_offset < IMAGE_HEIGHT && j + x_offset < IMAGE_WIDTH) {
                // Blend watermark with image using alpha blending
                image[i + y_offset][j + x_offset][0] = 
                    (uint8_t)((image[i + y_offset][j + x_offset][0] * 0.7) +
                               (watermark[i][j][0] * 0.3));
                image[i + y_offset][j + x_offset][1] = 
                    (uint8_t)((image[i + y_offset][j + x_offset][1] * 0.7) + 
                               (watermark[i][j][1] * 0.3));
                image[i + y_offset][j + x_offset][2] = 
                    (uint8_t)((image[i + y_offset][j + x_offset][2] * 0.7) + 
                               (watermark[i][j][2] * 0.3));
            }
        }
    }
}

// Function to generate a simple watermark
void generate_watermark(uint8_t watermark[WATERMARK_SIZE][WATERMARK_SIZE][3]) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            watermark[i][j][0] = 255; // Red channel
            watermark[i][j][1] = 0;   // Green channel
            watermark[i][j][2] = 0;   // Blue channel
        }
    }
}

// Function to save an image to a PPM file
void save_image(const char* filename, uint8_t image[IMAGE_HEIGHT][IMAGE_WIDTH][3]) {
    FILE* fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("Unable to write file");
        exit(EXIT_FAILURE);
    }

    fprintf(fp, "P6\n%d %d\n255\n", IMAGE_WIDTH, IMAGE_HEIGHT);
    fwrite(image, sizeof(uint8_t), IMAGE_WIDTH * IMAGE_HEIGHT * 3, fp);
    fclose(fp);
}

// Function to load a placeholder grayscale image (for demo purposes)
void load_image(uint8_t image[IMAGE_HEIGHT][IMAGE_WIDTH][3]) {
    for (int y = 0; y < IMAGE_HEIGHT; y++) {
        for (int x = 0; x < IMAGE_WIDTH; x++) {
            image[y][x][0] = (uint8_t)((x + y) % 256); // Red channel
            image[y][x][1] = (uint8_t)((x + y) % 256); // Green channel
            image[y][x][2] = (uint8_t)((x + y) % 256); // Blue channel
        }
    }
}

int main() {
    uint8_t image[IMAGE_HEIGHT][IMAGE_WIDTH][3];
    uint8_t watermark[WATERMARK_SIZE][WATERMARK_SIZE][3];

    // Load a dummy image
    load_image(image);
    
    // Generate a simple watermark
    generate_watermark(watermark);
    
    // Embed the watermark into the image at the offset of (200, 200)
    embed_watermark(image, watermark, 200, 200);
    
    // Save the watermarked image to PPM file
    save_image("watermarked_image.ppm", image);
    
    printf("Image watermarked successfully! Output saved as 'watermarked_image.ppm'.\n");
    return 0;
}