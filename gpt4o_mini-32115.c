//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define WIDTH 256
#define HEIGHT 256
#define WATERMARK_SIZE 16

void generate_synthetic_image(uint8_t img[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            img[i][j] = (i + j) % 256; // Create a gradient image
        }
    }
}

void embed_watermark(uint8_t img[HEIGHT][WIDTH], const char *watermark) {
    int wm_len = strlen(watermark);
    for (int i = 0; i < wm_len; ++i) {
        int x = (i / WIDTH) % (HEIGHT / 2);
        int y = (i % WIDTH);
        uint8_t watermark_value = (watermark[i] == '1') ? 255 : 0; // Choose color based on the watermark character
        img[x][y] = (img[x][y] & 0xFE) | (watermark_value >> 7); // Embed watermark as the least significant bit
    }
}

void extract_watermark(uint8_t img[HEIGHT][WIDTH], char *watermark) {
    for (int i = 0; i < WATERMARK_SIZE; ++i) {
        int x = (i / WIDTH) % (HEIGHT / 2);
        int y = (i % WIDTH);
        watermark[i] = (img[x][y] & 0x01) ? '1' : '0'; // Extract watermark from the least significant bit
    }
    watermark[WATERMARK_SIZE] = '\0'; // Null terminate the string
}

void save_image(const char *filename, uint8_t img[HEIGHT][WIDTH]) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        perror("Error opening file for writing");
        return;
    }
    // Simple PGM header
    fprintf(fp, "P5\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(img, sizeof(uint8_t), WIDTH * HEIGHT, fp);
    fclose(fp);
    printf("Image saved as: %s\n", filename);
}

void load_image(const char *filename, uint8_t img[HEIGHT][WIDTH]) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("Error opening file for reading");
        return;
    }
    char header[20];
    fgets(header, sizeof(header), fp); // Read magic number
    fgets(header, sizeof(header), fp); // Read width and height
    fgets(header, sizeof(header), fp); // Read max value
    fread(img, sizeof(uint8_t), WIDTH * HEIGHT, fp);
    fclose(fp);
}

int main(void) {
    uint8_t image[HEIGHT][WIDTH];
    char watermark[WATERMARK_SIZE + 1];

    generate_synthetic_image(image);
    printf("Synthetic image generated.\n");

    // Create a sample watermark
    strcpy(watermark, "1101001010011110");
    
    embed_watermark(image, watermark);
    printf("Watermark embedded.\n");

    save_image("watermarked_image.pgm", image);

    uint8_t extracted_image[HEIGHT][WIDTH];
    load_image("watermarked_image.pgm", extracted_image);
    char extracted_watermark[WATERMARK_SIZE + 1];
    
    extract_watermark(extracted_image, extracted_watermark);
    printf("Extracted watermark: %s\n", extracted_watermark);

    return 0;
}