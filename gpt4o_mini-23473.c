//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to embed a simple text watermark in an image represented by an array
void embed_watermark(char *image, const char *watermark, int image_size, int wm_size) {
    int i;
    for (i = 0; i < wm_size && (i < image_size); i++) {
        // Simple embedding: use the watermark characters to modify the image pixels
        image[i] = (image[i] & 0xFE) | (watermark[i] & 0x01); // Modify the least significant bit
    }
}

// Function to extract the watermark from the image
void extract_watermark(const char *image, char *watermark, int wm_size) {
    int i;
    for (i = 0; i < wm_size; i++) {
        watermark[i] = image[i] & 0x01; // Extract the least significant bit
    }
}

// Function to simulate an image as a char array and watermarking process
void simulate_watermarking() {
    const int image_size = 256;
    const int watermark_size = 32;

    // Simulate an image (for simplicity, just an array of chars)
    char image[image_size];
    for (int i = 0; i < image_size; i++) {
        image[i] = (char)(i % 256); // Fill with pixel values
    }

    // Define a simple watermark
    const char *watermark = "PeacefulWatermark"; // binary representation of the watermark
    char wm_binary[watermark_size];
    
    // Convert watermark string to binary
    for (int i = 0; i < watermark_size; i++) {
        wm_binary[i] = (i < strlen(watermark)) ? ((watermark[i] & 0x01) ? 1 : 0) : 0; // Simple binary encoding
    }

    // Embed the watermark in the image
    embed_watermark(image, wm_binary, image_size, watermark_size);

    // Simulate the process of sending the image
    printf("Image with Watermark embedded:\n");
    for (int i = 0; i < 16; i++) { // display first 16 'pixels'
        printf("%3d ", (unsigned char)image[i]);
    }
    printf("\n\n");

    // Extract the watermark from the modified image
    char extracted_wm[watermark_size];
    extract_watermark(image, extracted_wm, watermark_size);

    // Convert binary watermark back to characters
    printf("Extracted Watermark bits:\n");
    for (int i = 0; i < watermark_size; i++) {
        printf("%d", extracted_wm[i]);
    }
    printf("\n");

    // Convert binary to string representation to check if it retains original watermark
    printf("Converted and retained Watermark: ");
    for (int i = 0; i < watermark_size; i++) {
        if (i < strlen(watermark)) {
            printf("%c", extracted_wm[i] ? watermark[i] : '0');
        }
    }
    printf("\n");
}

// Main function to invoke watermark simulation
int main() {
    printf("Starting the Digital Watermarking Simulation...\n");
    simulate_watermarking();
    printf("Watermarking Process Completed. Peace be upon your data!\n");
    return 0;
}