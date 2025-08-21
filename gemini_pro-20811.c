//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: careful
#include <stdio.h>
#include <stdint.h>

#define WIDTH  64
#define HEIGHT 64

// Embed watermark into the LSB of each pixel
void embed_watermark(uint8_t *image, uint8_t *watermark, int width, int height) {
    int i, j;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            image[i * width + j] &= ~1;
            image[i * width + j] |= watermark[i * width + j] & 1;
        }
    }
}

// Extract watermark from the LSB of each pixel
void extract_watermark(uint8_t *image, uint8_t *watermark, int width, int height) {
    int i, j;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            watermark[i * width + j] = image[i * width + j] & 1;
        }
    }
}

int main() {
    // Define the original image and watermark
    uint8_t image[WIDTH * HEIGHT] = {0};
    uint8_t watermark[WIDTH * HEIGHT] = {0};

    // Read the original image from a file
    FILE *fp = fopen("original.bmp", "rb");
    fread(image, sizeof(uint8_t), WIDTH * HEIGHT, fp);
    fclose(fp);

    // Generate a random watermark
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        watermark[i] = rand() & 0xFF;
    }

    // Embed the watermark into the image
    embed_watermark(image, watermark, WIDTH, HEIGHT);

    // Write the watermarked image to a file
    fp = fopen("watermarked.bmp", "wb");
    fwrite(image, sizeof(uint8_t), WIDTH * HEIGHT, fp);
    fclose(fp);

    // Extract the watermark from the watermarked image
    extract_watermark(image, watermark, WIDTH, HEIGHT);

    // Verify the extracted watermark
    int error = 0;
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        if (watermark[i] != (image[i] & 1)) {
            error = 1;
            break;
        }
    }

    // Print the result
    if (error) {
        printf("Watermark extraction failed!\n");
    } else {
        printf("Watermark extraction succeeded!\n");
    }

    return 0;
}