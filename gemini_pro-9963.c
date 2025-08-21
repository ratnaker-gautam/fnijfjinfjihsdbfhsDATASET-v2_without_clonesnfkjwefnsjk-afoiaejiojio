//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: funny
#include <stdio.h>
#include <stdlib.h>

// Our secret watermark
const char *watermark = "LOL XD";

// Embed the watermark into an image
void embed_watermark(unsigned char *image, int width, int height) {
    // Iterate over each pixel
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Get the pixel's red, green, and blue values
            unsigned char red = image[3 * (y * width + x)];
            unsigned char green = image[3 * (y * width + x) + 1];
            unsigned char blue = image[3 * (y * width + x) + 2];

            // Embed the watermark by modifying the least significant bit of each color value
            red = (red & ~1) | ((watermark[y % strlen(watermark)] >> x % strlen(watermark)) & 1);
            green = (green & ~1) | ((watermark[(y + 1) % strlen(watermark)] >> x % strlen(watermark)) & 1);
            blue = (blue & ~1) | ((watermark[(y + 2) % strlen(watermark)] >> x % strlen(watermark)) & 1);

            // Update the pixel's color values
            image[3 * (y * width + x)] = red;
            image[3 * (y * width + x) + 1] = green;
            image[3 * (y * width + x) + 2] = blue;
        }
    }
}

// Extract the watermark from an image
char *extract_watermark(unsigned char *image, int width, int height) {
    // Allocate memory for the extracted watermark
    char *watermark = malloc(width * height + 1);

    // Iterate over each pixel
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Get the pixel's red, green, and blue values
            unsigned char red = image[3 * (y * width + x)];
            unsigned char green = image[3 * (y * width + x) + 1];
            unsigned char blue = image[3 * (y * width + x) + 2];

            // Extract the watermark by reading the least significant bit of each color value
            watermark[y * width + x] = ((red & 1) << 2) | ((green & 1) << 1) | (blue & 1);
        }
    }

    // Terminate the watermark string
    watermark[width * height] = '\0';

    // Return the extracted watermark
    return watermark;
}

int main() {
    // Load the image from a file
    FILE *fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        printf("Error: Could not open image file.\n");
        return 1;
    }

    // Read the image header
    unsigned char header[54];
    fread(header, 54, 1, fp);

    // Get the image width and height
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];

    // Allocate memory for the image data
    unsigned char *image = malloc(width * height * 3);

    // Read the image data
    fread(image, width * height * 3, 1, fp);

    // Close the image file
    fclose(fp);

    // Embed the watermark into the image
    embed_watermark(image, width, height);

    // Save the watermarked image to a file
    fp = fopen("watermarked_image.bmp", "wb");
    if (fp == NULL) {
        printf("Error: Could not open watermarked image file.\n");
        return 1;
    }

    // Write the image header
    fwrite(header, 54, 1, fp);

    // Write the image data
    fwrite(image, width * height * 3, 1, fp);

    // Close the watermarked image file
    fclose(fp);

    // Extract the watermark from the watermarked image
    char *extracted_watermark = extract_watermark(image, width, height);

    // Print the extracted watermark
    printf("Extracted watermark: %s\n", extracted_watermark);

    // Free the allocated memory
    free(image);
    free(extracted_watermark);

    return 0;
}