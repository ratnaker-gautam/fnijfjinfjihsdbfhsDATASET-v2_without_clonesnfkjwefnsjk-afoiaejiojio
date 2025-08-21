//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Embed a watermark into an image
void embed_watermark(unsigned char *image, int image_size, unsigned char *watermark, int watermark_size) {
    // Check if the image is large enough to hold the watermark
    if (image_size < watermark_size) {
        printf("Error: Image is too small to hold the watermark.\n");
        return;
    }

    // Embed the watermark into the image
    for (int i = 0; i < watermark_size; i++) {
        // Get the least significant bit of the watermark
        unsigned char bit = watermark[i] & 1;

        // Set the least significant bit of the image to the watermark bit
        image[i] = (image[i] & ~1) | bit;
    }
}

// Extract a watermark from an image
void extract_watermark(unsigned char *image, int image_size, unsigned char *watermark, int watermark_size) {
    // Check if the image is large enough to hold the watermark
    if (image_size < watermark_size) {
        printf("Error: Image is too small to contain the watermark.\n");
        return;
    }

    // Extract the watermark from the image
    for (int i = 0; i < watermark_size; i++) {
        // Get the least significant bit of the image
        unsigned char bit = image[i] & 1;

        // Set the least significant bit of the watermark to the image bit
        watermark[i] = (watermark[i] & ~1) | bit;
    }
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the correct number of arguments was provided
    if (argc != 4) {
        printf("Usage: %s <image_file> <watermark_file> <output_file>\n", argv[0]);
        return 1;
    }

    // Read the image file
    FILE *image_file = fopen(argv[1], "rb");
    if (image_file == NULL) {
        printf("Error: Could not open image file.\n");
        return 1;
    }

    // Get the size of the image file
    fseek(image_file, 0, SEEK_END);
    int image_size = ftell(image_file);
    fseek(image_file, 0, SEEK_SET);

    // Read the image data into a buffer
    unsigned char *image = malloc(image_size);
    if (image == NULL) {
        printf("Error: Could not allocate memory for image.\n");
        fclose(image_file);
        return 1;
    }

    fread(image, 1, image_size, image_file);
    fclose(image_file);

    // Read the watermark file
    FILE *watermark_file = fopen(argv[2], "rb");
    if (watermark_file == NULL) {
        printf("Error: Could not open watermark file.\n");
        free(image);
        return 1;
    }

    // Get the size of the watermark file
    fseek(watermark_file, 0, SEEK_END);
    int watermark_size = ftell(watermark_file);
    fseek(watermark_file, 0, SEEK_SET);

    // Read the watermark data into a buffer
    unsigned char *watermark = malloc(watermark_size);
    if (watermark == NULL) {
        printf("Error: Could not allocate memory for watermark.\n");
        fclose(watermark_file);
        free(image);
        return 1;
    }

    fread(watermark, 1, watermark_size, watermark_file);
    fclose(watermark_file);

    // Embed the watermark into the image
    embed_watermark(image, image_size, watermark, watermark_size);

    // Write the watermarked image to a file
    FILE *output_file = fopen(argv[3], "wb");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        free(image);
        free(watermark);
        return 1;
    }

    fwrite(image, 1, image_size, output_file);
    fclose(output_file);

    // Free the memory allocated for the image and watermark
    free(image);
    free(watermark);

    return 0;
}