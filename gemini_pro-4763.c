//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: protected
/* Digital Watermarking Example in C */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Embed watermark into image data
void embed_watermark(uint8_t *image_data, uint8_t *watermark, int image_size, int watermark_size) {
    int i, j, bit_pos;
    for (i = 0; i < watermark_size; i++) {
        for (j = 0; j < 8; j++) {
            bit_pos = i * 8 + j;
            if (bit_pos < image_size) {
                if ((watermark[i] & (1 << j)) != 0) {
                    image_data[bit_pos] |= 1;
                } else {
                    image_data[bit_pos] &= ~1;
                }
            }
        }
    }
}

// Extract watermark from image data
void extract_watermark(uint8_t *image_data, uint8_t *watermark, int image_size, int watermark_size) {
    int i, j, bit_pos;
    for (i = 0; i < watermark_size; i++) {
        for (j = 0; j < 8; j++) {
            bit_pos = i * 8 + j;
            if (bit_pos < image_size) {
                watermark[i] |= ((image_data[bit_pos] & 1) << j);
            }
        }
    }
}

int main() {
    // Image data (can be any arbitrary image stored as binary data)
    uint8_t image_data[] = {
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
        0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
        0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F
    };

    // Watermark data (can be any arbitrary text or binary data)
    uint8_t watermark[] = {
        0x48, 0x65, 0x6C, 0x6C, 0x6F, 0x20, 0x57, 0x6F,
        0x72, 0x6C, 0x64, 0x21
    };

    // Image size (in bytes)
    int image_size = sizeof(image_data);

    // Watermark size (in bytes)
    int watermark_size = sizeof(watermark);

    // Embed watermark into image data
    embed_watermark(image_data, watermark, image_size, watermark_size);

    // Extract watermark from image data
    uint8_t extracted_watermark[watermark_size];
    extract_watermark(image_data, extracted_watermark, image_size, watermark_size);

    // Print extracted watermark
    printf("Extracted watermark: ");
    for (int i = 0; i < watermark_size; i++) {
        printf("%c", extracted_watermark[i]);
    }
    printf("\n");

    return 0;
}