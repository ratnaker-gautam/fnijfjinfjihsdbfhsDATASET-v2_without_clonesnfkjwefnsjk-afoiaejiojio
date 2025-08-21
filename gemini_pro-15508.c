//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Embed a watermark into an image
void embed_watermark(unsigned char *image, int image_size, unsigned char *watermark, int watermark_size) {
    // Check if the watermark fits into the image
    if (watermark_size > image_size) {
        printf("Error: Watermark is too large to fit into the image.\n");
        return;
    }

    // Embed the watermark into the image by XORing the watermark with the least significant bits of the image pixels
    for (int i = 0; i < watermark_size; i++) {
        image[i] ^= watermark[i];
    }
}

// Extract a watermark from an image
void extract_watermark(unsigned char *image, int image_size, unsigned char *watermark, int watermark_size) {
    // Check if the watermark size matches the expected size
    if (watermark_size > image_size) {
        printf("Error: Watermark size does not match the expected size.\n");
        return;
    }

    // Extract the watermark from the image by XORing the least significant bits of the image pixels
    for (int i = 0; i < watermark_size; i++) {
        watermark[i] = image[i] ^ watermark[i];
    }
}

// Main function
int main() {
    // Read the image from a file
    FILE *image_file = fopen("image.bmp", "rb");
    if (image_file == NULL) {
        printf("Error: Could not open the image file.\n");
        return 1;
    }

    // Get the size of the image
    fseek(image_file, 0, SEEK_END);
    int image_size = ftell(image_file);
    rewind(image_file);

    // Allocate memory for the image data
    unsigned char *image = malloc(image_size);
    if (image == NULL) {
        printf("Error: Could not allocate memory for the image data.\n");
        fclose(image_file);
        return 1;
    }

    // Read the image data into memory
    fread(image, 1, image_size, image_file);
    fclose(image_file);

    // Read the watermark from a file
    FILE *watermark_file = fopen("watermark.bmp", "rb");
    if (watermark_file == NULL) {
        printf("Error: Could not open the watermark file.\n");
        free(image);
        return 1;
    }

    // Get the size of the watermark
    fseek(watermark_file, 0, SEEK_END);
    int watermark_size = ftell(watermark_file);
    rewind(watermark_file);

    // Allocate memory for the watermark data
    unsigned char *watermark = malloc(watermark_size);
    if (watermark == NULL) {
        printf("Error: Could not allocate memory for the watermark data.\n");
        fclose(watermark_file);
        free(image);
        return 1;
    }

    // Read the watermark data into memory
    fread(watermark, 1, watermark_size, watermark_file);
    fclose(watermark_file);

    // Embed the watermark into the image
    embed_watermark(image, image_size, watermark, watermark_size);

    // Write the watermarked image to a file
    FILE *watermarked_image_file = fopen("watermarked_image.bmp", "wb");
    if (watermarked_image_file == NULL) {
        printf("Error: Could not open the watermarked image file.\n");
        free(image);
        free(watermark);
        return 1;
    }

    // Write the watermarked image data to the file
    fwrite(image, 1, image_size, watermarked_image_file);
    fclose(watermarked_image_file);

    // Extract the watermark from the watermarked image
    unsigned char *extracted_watermark = malloc(watermark_size);
    if (extracted_watermark == NULL) {
        printf("Error: Could not allocate memory for the extracted watermark.\n");
        free(image);
        free(watermark);
        return 1;
    }

    extract_watermark(image, image_size, extracted_watermark, watermark_size);

    // Compare the extracted watermark to the original watermark
    int are_watermarks_equal = memcmp(extracted_watermark, watermark, watermark_size) == 0;

    // Print the result
    if (are_watermarks_equal) {
        printf("The watermark was successfully extracted from the image.\n");
    } else {
        printf("The watermark could not be extracted from the image.\n");
    }

    // Free the allocated memory
    free(image);
    free(watermark);
    free(extracted_watermark);

    return 0;
}