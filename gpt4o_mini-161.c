//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024
#define WATERMARK_SIZE 64

// Function to embed watermark in the image data
void embed_watermark(unsigned char *image, const char *watermark, size_t image_size, size_t watermark_size) {
    for (size_t i = 0; i < watermark_size; i++) {
        // Simple method: Modify the least significant bit of the image
        image[i] = (image[i] & 0xFE) | (watermark[i] & 0x01);
    }
}

// Function to extract watermark from the image data
void extract_watermark(unsigned char *image, unsigned char *watermark, size_t watermark_size) {
    for (size_t i = 0; i < watermark_size; i++) {
        watermark[i] = image[i] & 0x01;
    }
}

// Function to display watermark as a binary string
void display_watermark(const unsigned char *watermark, size_t size) {
    printf("Extracted Watermark: ");
    for (size_t i = 0; i < size; i++) {
        printf("%d", watermark[i]);
    }
    printf("\n");
}

int main() {
    unsigned char image[MAX_SIZE];        // Array to simulate image data
    unsigned char watermark[WATERMARK_SIZE] = {0}; // Watermark data
    unsigned char extracted_watermark[WATERMARK_SIZE] = {0}; // To hold extracted watermark
    FILE *image_file;

    // Initialize sample image data (in a real scenario, read from an actual file)
    for (size_t i = 0; i < MAX_SIZE; i++) {
        image[i] = rand() % 256; // Simulated pixel value
    }

    // Prepare a sample watermark (a simple binary pattern)
    for (size_t i = 0; i < WATERMARK_SIZE; i++) {
        watermark[i] = i % 2; // Alternate 0s and 1s
    }

    // Embed the watermark into the image
    embed_watermark(image, (const char *)watermark, MAX_SIZE, WATERMARK_SIZE);

    // Now extract the watermark from the image
    extract_watermark(image, extracted_watermark, WATERMARK_SIZE);

    // Display the extracted watermark
    display_watermark(extracted_watermark, WATERMARK_SIZE);

    // Optionally, save the modified image to a file (not implemented here)
    image_file = fopen("watermarked_image.dat", "wb");
    if (image_file == NULL) {
        fprintf(stderr, "Error opening file for writing.\n");
        return EXIT_FAILURE;
    }
    fwrite(image, sizeof(unsigned char), MAX_SIZE, image_file);
    fclose(image_file);

    printf("Watermarking process completed successfully!\n");
    return EXIT_SUCCESS;
}