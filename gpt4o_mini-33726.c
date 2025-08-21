//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define WIDTH 256
#define HEIGHT 256

void embed_watermark(uint8_t img[HEIGHT][WIDTH], const char *watermark) {
    int w_len = strlen(watermark);
    for (int i = 0; i < w_len; i++) {
        for (int j = 0; j < 8; j++) {
            if (i * 8 + j < HEIGHT * WIDTH) {
                img[(i * 8 + j) / WIDTH][(i * 8 + j) % WIDTH] = 
                    (img[(i * 8 + j) / WIDTH][(i * 8 + j) % WIDTH] & 0xFE) | ((watermark[i] >> (7 - j)) & 1);
            }
        }
    }
}

void save_image(const char *filename, uint8_t img[HEIGHT][WIDTH]) {
    FILE *f = fopen(filename, "wb");
    if (!f) return;
    for (int i = 0; i < HEIGHT; i++) {
        fwrite(img[i], sizeof(uint8_t), WIDTH, f);
    }
    fclose(f);
}

void load_image(const char *filename, uint8_t img[HEIGHT][WIDTH]) {
    FILE *f = fopen(filename, "rb");
    if (!f) exit(1);
    for (int i = 0; i < HEIGHT; i++) {
        fread(img[i], sizeof(uint8_t), WIDTH, f);
    }
    fclose(f);
}

void extract_watermark(uint8_t img[HEIGHT][WIDTH], char *watermark, int max_length) {
    for (int i = 0; i < max_length; i++) {
        watermark[i] = 0;
        for (int j = 0; j < 8; j++) {
            if (i * 8 + j < HEIGHT * WIDTH) {
                watermark[i] |= (img[(i * 8 + j) / WIDTH][(i * 8 + j) % WIDTH] & 1) << (7 - j);
            }
        }
    }
    watermark[max_length] = '\0';
}

int main() {
    uint8_t image[HEIGHT][WIDTH] = {0};
    char *watermark = "WATERMARK";
    char extracted[20] = {0};

    // Initialize a dummy image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = (i + j) % 256; // Simple gradient
        }
    }
    
    // Show the original state
    printf("Original Image Loaded!\n");

    // Embed the watermark
    embed_watermark(image, watermark);
    save_image("watermarked_image.bin", image);
    printf("Watermark Embedded and Image Saved!\n");

    // Load the watermarked image
    load_image("watermarked_image.bin", image);
    printf("Watermarked Image Loaded!\n");

    // Extract the watermark
    extract_watermark(image, extracted, strlen(watermark));
    printf("Extracted Watermark: %s\n", extracted);

    return 0;
}