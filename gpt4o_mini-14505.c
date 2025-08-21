//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define WIDTH 256
#define HEIGHT 256
#define WATERMARK_SIZE 32

typedef uint8_t Pixel;

void embed_watermark(Pixel image[HEIGHT][WIDTH], Pixel watermark[WATERMARK_SIZE][WATERMARK_SIZE]) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            // Embed watermark in the least significant bit of the image pixel
            image[i + 10][j + 10] = (image[i + 10][j + 10] & 0xFE) | (watermark[i][j] & 0x01);
        }
    }
}

void extract_watermark(Pixel image[HEIGHT][WIDTH], Pixel watermark[WATERMARK_SIZE][WATERMARK_SIZE]) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            // Extract the watermark from the least significant bit of the image pixel
            watermark[i][j] = (image[i + 10][j + 10] & 0x01);
        }
    }
}

void create_image(Pixel image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = (i * WIDTH + j) % 256; // Simple gradient image
        }
    }
}

void create_watermark(Pixel watermark[WATERMARK_SIZE][WATERMARK_SIZE]) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            watermark[i][j] = (i + j) % 2; // Simple checkerboard pattern as watermark
        }
    }
}

void save_image(const char *filename, Pixel image[HEIGHT][WIDTH]) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Error opening file");
        return;
    }
    fwrite(image, sizeof(Pixel), HEIGHT * WIDTH, file);
    fclose(file);
}

void load_image(const char *filename, Pixel image[HEIGHT][WIDTH]) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        return;
    }
    fread(image, sizeof(Pixel), HEIGHT * WIDTH, file);
    fclose(file);
}

void print_watermark(Pixel watermark[WATERMARK_SIZE][WATERMARK_SIZE]) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            printf("%d ", watermark[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Pixel image[HEIGHT][WIDTH];
    Pixel watermark[WATERMARK_SIZE][WATERMARK_SIZE];

    printf("Creating image...\n");
    create_image(image);

    printf("Creating watermark...\n");
    create_watermark(watermark);

    printf("Embedding watermark...\n");
    embed_watermark(image, watermark);

    save_image("watermarked_image.raw", image);

    printf("Watermarking process complete.\n");

    // Simulate loading the watermarked image
    Pixel loaded_image[HEIGHT][WIDTH];
    load_image("watermarked_image.raw", loaded_image);
    
    Pixel extracted_watermark[WATERMARK_SIZE][WATERMARK_SIZE] = {0};
    extract_watermark(loaded_image, extracted_watermark);

    printf("Extracted watermark:\n");
    print_watermark(extracted_watermark);

    return 0;
}