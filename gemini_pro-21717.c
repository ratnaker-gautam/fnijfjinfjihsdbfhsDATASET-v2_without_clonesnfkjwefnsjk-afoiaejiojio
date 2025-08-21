//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

int main() {
    unsigned char image[MAX_SIZE], watermark[MAX_SIZE], watermarked[MAX_SIZE];
    int image_size, watermark_size, i, j, k, l, m, n;

    // Read image
    FILE *image_file = fopen("image.bmp", "rb");
    if (image_file == NULL) {
        printf("Error opening image file!\n");
        return -1;
    }
    image_size = fread(image, 1, MAX_SIZE, image_file);
    fclose(image_file);

    // Read watermark
    FILE *watermark_file = fopen("watermark.bmp", "rb");
    if (watermark_file == NULL) {
        printf("Error opening watermark file!\n");
        return -1;
    }
    watermark_size = fread(watermark, 1, MAX_SIZE, watermark_file);
    fclose(watermark_file);

    // Embed watermark
    for (i = 0; i < image_size; i++) {
        for (j = 0; j < watermark_size; j++) {
            k = i + j * image_size;
            l = j * watermark_size;
            m = image[k] & 0xF0;
            n = (watermark[l] >> 4) & 0x0F;
            image[k] = (m | n) & 0xFF;
        }
    }

    // Write watermarked image
    FILE *watermarked_file = fopen("watermarked.bmp", "wb");
    if (watermarked_file == NULL) {
        printf("Error opening watermarked image file!\n");
        return -1;
    }
    fwrite(image, 1, image_size, watermarked_file);
    fclose(watermarked_file);

    printf("Watermarking successful!\n");
    return 0;
}