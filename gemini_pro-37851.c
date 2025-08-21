//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to embed watermark into an image
int embed_watermark(unsigned char *image, int image_size, unsigned char *watermark, int watermark_size) {
    // Check if image size is large enough to hold watermark
    if (image_size < watermark_size) {
        printf("Error: Image size is too small to hold watermark.\n");
        return -1;
    }

    // Embed watermark into image by modifying least significant bits of pixels
    for (int i = 0; i < watermark_size; i++) {
        // Get the least significant bit of the watermark
        unsigned char watermark_bit = watermark[i] & 1;

        // Modify the least significant bit of the image pixel
        image[i] = (image[i] & ~1) | watermark_bit;
    }

    return 0;
}

// Function to extract watermark from an image
int extract_watermark(unsigned char *image, int image_size, unsigned char *watermark, int watermark_size) {
    // Extract watermark from image by reading least significant bits of pixels
    for (int i = 0; i < watermark_size; i++) {
        // Get the least significant bit of the image pixel
        unsigned char image_bit = image[i] & 1;

        // Set the corresponding bit in the watermark
        watermark[i] |= image_bit;
    }

    return 0;
}

int main() {
    // Define the original image
    unsigned char image[] = {
        0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00,
        0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF,
        0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00,
        0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF
    };
    int image_size = sizeof(image);

    // Define the watermark
    unsigned char watermark[] = {
        0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01
    };
    int watermark_size = sizeof(watermark);

    // Embed the watermark into the image
    int embed_status = embed_watermark(image, image_size, watermark, watermark_size);
    if (embed_status != 0) {
        printf("Error: Could not embed watermark into image.\n");
        return 1;
    }

    // Extract the watermark from the image
    unsigned char extracted_watermark[watermark_size];
    int extract_status = extract_watermark(image, image_size, extracted_watermark, watermark_size);
    if (extract_status != 0) {
        printf("Error: Could not extract watermark from image.\n");
        return 1;
    }

    // Compare the original watermark with the extracted watermark
    int compare_result = memcmp(watermark, extracted_watermark, watermark_size);
    if (compare_result != 0) {
        printf("Error: Extracted watermark does not match original watermark.\n");
        return 1;
    } else {
        printf("Watermark successfully embedded and extracted!\n");
    }

    return 0;
}