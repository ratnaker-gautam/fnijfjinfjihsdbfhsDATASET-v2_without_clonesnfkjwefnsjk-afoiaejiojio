//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_SIZE 1024

// Function to embed the watermark into the image
void embedWatermark(unsigned char *image, int imageSize, unsigned char *watermark, int watermarkSize) {
    // Check if the watermark size is within the image size
    if (watermarkSize > imageSize) {
        printf("Watermark size is too large for the image.\n");
        return;
    }

    // Embed the watermark into the image by modifying the least significant bits of the pixel values
    for (int i = 0; i < watermarkSize; i++) {
        image[i] = (image[i] & 0xFE) | (watermark[i] & 0x01);
    }
}

// Function to extract the watermark from the image
void extractWatermark(unsigned char *image, int imageSize, unsigned char *watermark, int watermarkSize) {
    // Extract the watermark from the image by extracting the least significant bits of the pixel values
    for (int i = 0; i < watermarkSize; i++) {
        watermark[i] = image[i] & 0x01;
    }
}

// Function to generate a random watermark of the specified size
void generateWatermark(unsigned char *watermark, int watermarkSize) {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a random watermark
    for (int i = 0; i < watermarkSize; i++) {
        watermark[i] = rand() % 2;
    }
}

// Function to load an image from a file
unsigned char *loadImage(char *filename, int *imageSize) {
    // Open the image file
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Could not open image file.\n");
        return NULL;
    }

    // Get the size of the image file
    fseek(fp, 0, SEEK_END);
    *imageSize = ftell(fp);
    rewind(fp);

    // Allocate memory for the image data
    unsigned char *image = (unsigned char *)malloc(*imageSize);
    if (image == NULL) {
        printf("Could not allocate memory for image data.\n");
        fclose(fp);
        return NULL;
    }

    // Read the image data from the file
    fread(image, 1, *imageSize, fp);

    // Close the image file
    fclose(fp);

    // Return the image data
    return image;
}

// Function to save an image to a file
void saveImage(char *filename, unsigned char *image, int imageSize) {
    // Open the image file
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Could not open image file.\n");
        return;
    }

    // Write the image data to the file
    fwrite(image, 1, imageSize, fp);

    // Close the image file
    fclose(fp);
}

// Main function
int main() {
    // Define the input image file and watermark file
    char *inputImageFile = "input.bmp";
    char *outputImageFile = "output.bmp";
    char *watermarkFile = "watermark.txt";

    // Load the input image
    int imageSize;
    unsigned char *image = loadImage(inputImageFile, &imageSize);
    if (image == NULL) {
        return 1;
    }

    // Generate a random watermark
    int watermarkSize = 100;
    unsigned char *watermark = (unsigned char *)malloc(watermarkSize);
    if (watermark == NULL) {
        printf("Could not allocate memory for watermark.\n");
        free(image);
        return 1;
    }
    generateWatermark(watermark, watermarkSize);

    // Embed the watermark into the image
    embedWatermark(image, imageSize, watermark, watermarkSize);

    // Save the watermarked image
    saveImage(outputImageFile, image, imageSize);

    // Extract the watermark from the watermarked image
    unsigned char *extractedWatermark = (unsigned char *)malloc(watermarkSize);
    if (extractedWatermark == NULL) {
        printf("Could not allocate memory for extracted watermark.\n");
        free(image);
        free(watermark);
        return 1;
    }
    extractWatermark(image, imageSize, extractedWatermark, watermarkSize);

    // Compare the original watermark with the extracted watermark
    int numErrors = 0;
    for (int i = 0; i < watermarkSize; i++) {
        if (watermark[i] != extractedWatermark[i]) {
            numErrors++;
        }
    }

    // Print the number of errors in the extracted watermark
    printf("Number of errors in the extracted watermark: %d\n", numErrors);

    // Free the allocated memory
    free(image);
    free(watermark);
    free(extractedWatermark);

    return 0;
}