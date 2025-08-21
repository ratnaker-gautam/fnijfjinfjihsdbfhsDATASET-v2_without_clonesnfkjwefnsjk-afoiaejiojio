//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <complex.h>

// Defines the size of the watermark to be embedded
#define WATERMARK_SIZE 64

// Defines the threshold for watermark detection
#define DETECTION_THRESHOLD 0.5

// Function to embed the watermark into the image
void embed_watermark(unsigned char *image, int width, int height, unsigned char *watermark) {
    // Convert the watermark from a string of bits to an array of complex numbers
    complex double watermark_complex[WATERMARK_SIZE];
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        watermark_complex[i] = watermark[i] ? 1.0 : -1.0;
    }

    // Perform the spread spectrum embedding
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Calculate the phase of the pixel at (x, y)
            double phase = atan2(image[y * width + x], image[y * width + x + 1]);

            // Add the watermark to the phase
            phase += watermark_complex[y % WATERMARK_SIZE] * M_PI / 180.0;

            // Convert the phase back to a complex number
            image[y * width + x] = cos(phase);
            image[y * width + x + 1] = sin(phase);
        }
    }
}

// Function to detect the watermark from the image
unsigned char *detect_watermark(unsigned char *image, int width, int height) {
    // Allocate memory for the detected watermark
    unsigned char *watermark = malloc(WATERMARK_SIZE);

    // Perform the spread spectrum detection
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Calculate the phase of the pixel at (x, y)
            double phase = atan2(image[y * width + x], image[y * width + x + 1]);

            // Extract the watermark from the phase
            watermark[y % WATERMARK_SIZE] += phase > 0.0 ? 1.0 : -1.0;
        }
    }

    // Normalize the watermark
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        watermark[i] /= (width * height);
    }

    // Threshold the watermark
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        watermark[i] = watermark[i] > DETECTION_THRESHOLD ? 1.0 : 0.0;
    }

    // Return the detected watermark
    return watermark;
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the arguments are valid
    if (argc != 4) {
        printf("Usage: %s <image> <watermark> <output>\n", argv[0]);
        return 1;
    }

    // Read the image from the file
    FILE *image_file = fopen(argv[1], "rb");
    if (image_file == NULL) {
        printf("Error: Could not open image file.\n");
        return 1;
    }
    unsigned char *image = malloc(3 * 512 * 512);
    fread(image, 1, 3 * 512 * 512, image_file);
    fclose(image_file);

    // Read the watermark from the file
    FILE *watermark_file = fopen(argv[2], "rb");
    if (watermark_file == NULL) {
        printf("Error: Could not open watermark file.\n");
        return 1;
    }
    unsigned char *watermark = malloc(WATERMARK_SIZE);
    fread(watermark, 1, WATERMARK_SIZE, watermark_file);
    fclose(watermark_file);

    // Embed the watermark into the image
    embed_watermark(image, 512, 512, watermark);

    // Write the watermarked image to the file
    FILE *output_file = fopen(argv[3], "wb");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        return 1;
    }
    fwrite(image, 1, 3 * 512 * 512, output_file);
    fclose(output_file);

    // Detect the watermark from the image
    unsigned char *detected_watermark = detect_watermark(image, 512, 512);

    // Print the detected watermark
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        printf("%d", detected_watermark[i]);
    }
    printf("\n");

    // Free the allocated memory
    free(image);
    free(watermark);
    free(detected_watermark);

    return 0;
}