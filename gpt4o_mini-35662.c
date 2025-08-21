//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MSG_LEN 256
#define MAX_IMAGE_SIZE 1024 // Example size for simplicity

// Function to embed watermark in the image
void embed_watermark(char *image, const char *watermark) {
    int msg_len = strlen(watermark);
    int image_len = strlen(image);
    
    // Basic check to ensure watermark fits in the image; wildly simplified
    if (msg_len > image_len) {
        printf("Error: Watermark is too large to embed in the image.\n");
        return;
    }

    for (int i = 0; i < msg_len; i++) {
        if (i < image_len) {
            image[i] = (image[i] & 0xFC) | (watermark[i] & 0x03); // Simple LSB embedding
        }
    }
}

// Function to extract watermark from the image
void extract_watermark(const char *image, char *watermark, int msg_len) {
    for (int i = 0; i < msg_len; i++) {
        watermark[i] = (image[i] & 0x03); // Retrieve watermark
    }
    watermark[msg_len] = '\0'; // Null-terminate the string
}

// Function to load a simple image from a file
int load_image(const char *filename, char *image) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open image file %s\n", filename);
        return 0;
    }
    fgets(image, MAX_IMAGE_SIZE, file);
    fclose(file);
    return 1;
}

// Function to save modified image to a new file
void save_image(const char *filename, const char *image) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        fprintf(stderr, "Could not open output file %s\n", filename);
        return;
    }
    fputs(image, file);
    fclose(file);
}

// Main function to demonstrate digital watermarking
int main() {
    char image[MAX_IMAGE_SIZE] = "This is a simple image data representation.";
    char watermark[MAX_MSG_LEN];
    char extracted_watermark[MAX_MSG_LEN];
    
    printf("Enter watermark message (max %d characters): ", MAX_MSG_LEN - 1);
    fgets(watermark, MAX_MSG_LEN, stdin);
    watermark[strcspn(watermark, "\n")] = 0; // Remove newline

    printf("Original image: %s\n", image);
    
    // Embed the watermark in the image
    embed_watermark(image, watermark);
    printf("Image after watermark embedding: %s\n", image);
    
    // Extract the watermark from the image
    extract_watermark(image, extracted_watermark, strlen(watermark));
    printf("Extracted watermark: %s\n", extracted_watermark);
    
    // Save the modified image to a file
    save_image("watermarked_image.txt", image);
    printf("Watermarked image saved as watermarked_image.txt\n");

    return 0;
}