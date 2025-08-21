//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

// Define the watermark size
#define WM_SIZE 8

// Define the watermark data
unsigned char watermark[WM_SIZE] = { 0, 1, 0, 1, 0, 1, 0, 1 };

// Embed the watermark into the image
void embed_watermark(unsigned char *image, int width, int height) {
    // Calculate the step size for embedding the watermark
    int step_size = width / WM_SIZE;

    // Embed the watermark into the image
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Get the pixel value
            unsigned char pixel = image[y * width + x];

            // Embed the watermark bit
            if (watermark[x / step_size] == 1) {
                pixel |= 0x01;
            } else {
                pixel &= ~0x01;
            }

            // Set the pixel value
            image[y * width + x] = pixel;
        }
    }
}

// Extract the watermark from the image
void extract_watermark(unsigned char *image, int width, int height) {
    // Calculate the step size for extracting the watermark
    int step_size = width / WM_SIZE;

    // Extract the watermark from the image
    for (int x = 0; x < WM_SIZE; x++) {
        // Get the average pixel value for the watermark bit
        int avg = 0;
        for (int y = 0; y < height; y++) {
            avg += image[y * width + x * step_size] & 0x01;
        }
        avg /= height;

        // Set the watermark bit
        watermark[x] = avg > 0;
    }
}

// Display the watermark
void display_watermark() {
    printf("Watermark: ");
    for (int i = 0; i < WM_SIZE; i++) {
        printf("%d", watermark[i]);
    }
    printf("\n");
}

// Main function
int main() {
    // Load the image
    unsigned char *image = malloc(sizeof(unsigned char) * 640 * 480);
    FILE *fp = fopen("image.pgm", "rb");
    fread(image, sizeof(unsigned char), 640 * 480, fp);
    fclose(fp);

    // Embed the watermark
    embed_watermark(image, 640, 480);

    // Save the watermarked image
    fp = fopen("watermarked_image.pgm", "wb");
    fwrite(image, sizeof(unsigned char), 640 * 480, fp);
    fclose(fp);

    // Extract the watermark
    extract_watermark(image, 640, 480);

    // Display the watermark
    display_watermark();

    return 0;
}