//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define WIDTH 640
#define HEIGHT 480
#define MARKER "CYBERPUNK"

// Structure for image data
typedef struct {
    uint8_t r, g, b; // Color channels
} Pixel;

typedef struct {
    Pixel pixels[HEIGHT][WIDTH];
} Image;

// Function to load an image (dummy function in this example)
void load_image(const char* filename, Image* img) {
    // In a real implementation, you would load image data from a file.
    // Here we set all pixels to black for the sake of the demo.
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            img->pixels[y][x].r = 0;
            img->pixels[y][x].g = 0;
            img->pixels[y][x].b = 0;
        }
    }
}

// Function to save an image (dummy function in this example)
void save_image(const char* filename, Image* img) {
    // In a real implementation, you would save image data to a file.
    printf("Image saved to %s\n", filename);
}

// Function to embed watermark
void embed_watermark(Image* img, const char* watermark) {
    size_t len = strlen(watermark);
    int wIndex = 0;

    // Embed the watermark using pixel manipulation
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Embed watermark into the least significant bit of the blue channel
            if (wIndex < len) {
                img->pixels[y][x].b = (img->pixels[y][x].b & ~1) | (watermark[wIndex] & 1);
                wIndex++;
            }
            if (wIndex >= len) break;
        }
        if (wIndex >= len) break;
    }
}

// Function to extract watermark
void extract_watermark(Image* img, char* watermark, size_t size) {
    int wIndex = 0;

    // Extract watermark from watermark embedded data
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (wIndex < size) {
                watermark[wIndex] = (img->pixels[y][x].b & 1) + '0'; // store extracted bits
                wIndex++;
            }
            if (wIndex >= size) break;
        }
        if (wIndex >= size) break;
    }
    watermark[wIndex] = '\0'; // null-terminate the string
}

// Main function
int main() {
    Image img;
    const char* filename = "output_image.bmp"; // Placeholder for filename
    const char* watermark = MARKER; // Watermark to be embedded
    char extracted_watermark[20]; // Buffer to store the extracted watermark

    // Load the image
    load_image(filename, &img);
    printf("Image loaded: %s\n", filename);

    // Embed the watermark
    embed_watermark(&img, watermark);
    printf("Embedded watermark: %s\n", watermark);

    // Extract the watermark
    extract_watermark(&img, extracted_watermark, strlen(watermark));
    printf("Extracted watermark: %s\n", extracted_watermark);

    // Save the modified image
    save_image(filename, &img);
    
    return 0;
}