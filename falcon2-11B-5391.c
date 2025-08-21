//Falcon2-11B DATASET v1.0 Category: Digital Watermarking ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>

// Define constants for image size and watermark size
#define IMAGE_SIZE 1000
#define WATERMARK_SIZE 100

// Define a function to generate a random watermark
void generate_watermark(unsigned char* watermark) {
    // Use the current time as the seed for the random number generator
    srand(time(NULL));
    
    // Generate a random watermark by filling it with random bytes
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        watermark[i] = (unsigned char)rand();
    }
}

// Define a function to embed the watermark into the image
void embed_watermark(unsigned char* image, unsigned char* watermark, unsigned char* output) {
    // Set the output image to all zeros
    for (int i = 0; i < IMAGE_SIZE; i++) {
        output[i] = 0;
    }
    
    // Iterate over each pixel in the image
    for (int y = 0; y < IMAGE_SIZE; y++) {
        for (int x = 0; x < IMAGE_SIZE; x++) {
            // Get the original pixel value
            unsigned char pixel = image[y * IMAGE_SIZE + x];
            
            // If the pixel value is less than or equal to the watermark value, embed the watermark pixel value
            if (pixel <= watermark[0]) {
                output[y * IMAGE_SIZE + x] = watermark[0];
            }
        }
    }
}

// Define a function to extract the watermark from the image
void extract_watermark(unsigned char* image, unsigned char* output) {
    // Set the output watermark to all zeros
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        output[i] = 0;
    }
    
    // Iterate over each pixel in the image
    for (int y = 0; y < IMAGE_SIZE; y++) {
        for (int x = 0; x < IMAGE_SIZE; x++) {
            // Get the pixel value
            unsigned char pixel = image[y * IMAGE_SIZE + x];
            
            // If the pixel value is less than or equal to the watermark value, extract the watermark pixel value
            if (pixel <= output[0]) {
                output[0] = pixel;
            }
        }
    }
}

int main() {
    // Generate a random watermark
    unsigned char watermark[WATERMARK_SIZE];
    generate_watermark(watermark);
    
    // Open an image file in binary mode
    FILE* image_file = fopen("image.jpg", "rb");
    if (image_file == NULL) {
        printf("Error opening image file.\n");
        return 1;
    }
    
    // Read the image data into an array
    unsigned char image[IMAGE_SIZE * IMAGE_SIZE];
    fread(image, sizeof(unsigned char), IMAGE_SIZE * IMAGE_SIZE, image_file);
    
    // Close the image file
    fclose(image_file);
    
    // Open an output file in binary mode
    FILE* output_file = fopen("output.jpg", "wb");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        return 1;
    }
    
    // Embed the watermark into the image
    unsigned char output[IMAGE_SIZE * IMAGE_SIZE];
    embed_watermark(image, watermark, output);
    
    // Write the output image data to the output file
    fwrite(output, sizeof(unsigned char), IMAGE_SIZE * IMAGE_SIZE, output_file);
    
    // Close the output file
    fclose(output_file);
    
    // Extract the watermark from the image
    unsigned char watermark_output[WATERMARK_SIZE];
    extract_watermark(image, watermark_output);
    
    // Print the extracted watermark
    printf("Extracted watermark: ");
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        printf("%d ", watermark_output[i]);
    }
    printf("\n");
    
    return 0;
}