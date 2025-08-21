//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define WATERMARK_SIZE 10
#define IMAGE_SIZE 1024

// Structure to hold image data
typedef struct {
    uint8_t data[IMAGE_SIZE];
} Image;

// Function to embed a watermark into the image
void embed_watermark(Image *img, const char *watermark) {
    if (strlen(watermark) > WATERMARK_SIZE) {
        fprintf(stderr, "Watermark is too large. Max size is %d.\n", WATERMARK_SIZE);
        exit(EXIT_FAILURE);
    }

    // Embed watermark at the end of the image data
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        img->data[IMAGE_SIZE - WATERMARK_SIZE + i] = watermark[i];
    }

    printf("Watermark embedded successfully: %s\n", watermark);
}

// Function to extract the watermark from the image
void extract_watermark(const Image *img, char *watermark) {
    // Extract watermark from the end of the image data
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        watermark[i] = img->data[IMAGE_SIZE - WATERMARK_SIZE + i];
    }
    watermark[WATERMARK_SIZE] = '\0';  // Null terminate the string
}

// Function to simulate loading an image
void load_image(Image *img) {
    // For demonstration, we fill the image with random data
    for (int i = 0; i < IMAGE_SIZE; i++) {
        img->data[i] = rand() % 256;
    }
    printf("Image loaded with random data.\n");
}

// Function to simulate saving the image
void save_image(const Image *img) {
    // Simulate saving by printing a message
    printf("Image saved with watermark.\n");
}

// Paranoid function to check watermark validity
void validate_watermark(const char *extracted, const char *expected) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        if (extracted[i] != expected[i]) {
            fprintf(stderr, "Watermark mismatch detected! Potential tampering.\n");
            exit(EXIT_FAILURE);
        }
    }
    printf("Watermark validation successful: %s\n", expected);
}

int main() {
    // Seed the random number generator for image loading
    srand((unsigned)time(NULL));

    Image img;
    char watermark[WATERMARK_SIZE + 1] = "Sec123456";
    char extracted_watermark[WATERMARK_SIZE + 1];

    // Load image with paranoid caution
    load_image(&img);

    // Embed watermark
    embed_watermark(&img, watermark);

    // Save image, paranoid about tampering
    save_image(&img);

    // Extract watermark
    extract_watermark(&img, extracted_watermark);
    printf("Extracted Watermark: %s\n", extracted_watermark);

    // Validate watermark
    validate_watermark(extracted_watermark, watermark);

    // Finish the paranoid operation
    printf("All operations completed without errors, transparency maintained.\n");
    return EXIT_SUCCESS;
}