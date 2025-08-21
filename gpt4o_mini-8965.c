//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define WATERMARK_SIZE 8
#define IMAGE_SIZE 256

typedef struct {
    uint8_t r, g, b; // Red, Green, Blue channels
} Pixel;

typedef struct {
    Pixel pixels[IMAGE_SIZE][IMAGE_SIZE];
} Image;

void initialize_image(Image *img) {
    for (int i = 0; i < IMAGE_SIZE; i++) {
        for (int j = 0; j < IMAGE_SIZE; j++) {
            img->pixels[i][j].r = rand() % 256; // Random R value
            img->pixels[i][j].g = rand() % 256; // Random G value
            img->pixels[i][j].b = rand() % 256; // Random B value
        }
    }
}

void apply_watermark(Image *img, const char *watermark) {
    int watermark_length = strlen(watermark);
    if (watermark_length > WATERMARK_SIZE) {
        fprintf(stderr, "Watermark is too long!\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < watermark_length; i++) {
        for (int bit = 0; bit < 8; bit++) {
            int x = i % IMAGE_SIZE;
            int y = i / IMAGE_SIZE;

            // Retrieve the pixel
            Pixel *pixel = &img->pixels[x][y];
            // Alter the Blue channel based on watermark bit
            if (watermark[i] & (1 << (7 - bit))) {
                pixel->b |= 1;  // Set LSB
            } else {
                pixel->b &= ~1; // Clear LSB
            }
        }
    }
}

void extract_watermark(const Image *img, char *watermark) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        watermark[i] = 0; // Initialize watermark character
        
        // Extract bits from the image
        for (int bit = 0; bit < 8; bit++) {
            int x = i % IMAGE_SIZE;
            int y = i / IMAGE_SIZE;
            const Pixel *pixel = &img->pixels[x][y];
            
            if (pixel->b & 1) {
                watermark[i] |= (1 << (7 - bit)); // Set the bit
            }
        }
    }
    watermark[WATERMARK_SIZE] = '\0'; // Null-terminate the string
}

void save_image(const Image *img, const char *filename) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        fprintf(stderr, "Cannot open file %s\n", filename);
        exit(EXIT_FAILURE);
    }
    fwrite(img, sizeof(Image), 1, f);
    fclose(f);
}

void load_image(Image *img, const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (!f) {
        fprintf(stderr, "Cannot open file %s\n", filename);
        exit(EXIT_FAILURE);
    }
    fread(img, sizeof(Image), 1, f);
    fclose(f);
}

int main() {
    srand((unsigned int)time(NULL));

    Image img;
    initialize_image(&img);

    const char watermark[WATERMARK_SIZE + 1] = "Hidden!";
    printf("Applying watermark: %s\n", watermark);
    apply_watermark(&img, watermark);

    save_image(&img, "watermarked_image.bin");

    Image loaded_img;
    load_image(&loaded_img, "watermarked_image.bin");

    char extracted_watermark[WATERMARK_SIZE + 1];
    extract_watermark(&loaded_img, extracted_watermark);
    printf("Extracted watermark: %s\n", extracted_watermark);

    return 0;
}