//GPT-4o-mini DATASET v1.0 Category: Image to ASCII art converter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IMG_WIDTH 80                // Desired width of ASCII art
#define IMG_HEIGHT 20               // Desired height of ASCII art
#define PIXEL_COUNT (IMG_WIDTH * IMG_HEIGHT)

// Define the characters used for shading
const char *SHADING_CHARS = " .:-=+*%@#"; // Characters from light to dark
#define MAX_SHADING_CHARS (sizeof(SHADING_CHARS) - 1)

typedef struct {
    unsigned char r, g, b;          // RGB color values
} Pixel;

Pixel image[IMG_WIDTH][IMG_HEIGHT]; // Image data storage
char asciiArt[IMG_HEIGHT][IMG_WIDTH + 1]; // ASCII art storage

// Function to compute brightness of a pixel
float pixelBrightness(Pixel pixel) {
    return (0.2989 * pixel.r + 0.5870 * pixel.g + 0.1140 * pixel.b) / 255.0;
}

// Function to convert a pixel to ASCII
char getAsciiCharFromBrightness(float brightness) {
    int index = (int)(brightness * MAX_SHADING_CHARS);
    if (index < 0) index = 0;
    if (index >= MAX_SHADING_CHARS) index = MAX_SHADING_CHARS - 1;
    return SHADING_CHARS[index];
}

// Function to convert the image into ASCII art
void convertImageToAscii(int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            float brightness = pixelBrightness(image[x][y]);
            asciiArt[y][x] = getAsciiCharFromBrightness(brightness);
        }
        asciiArt[y][width] = '\0'; // Null-terminate the string
    }
}

// Function to simulate loading an image (this would be replaced with actual image loading in a real implementation)
void loadImage() {
    // Initialize image with random data for demonstration
    for (int y = 0; y < IMG_HEIGHT; y++) {
        for (int x = 0; x < IMG_WIDTH; x++) {
            image[x][y].r = rand() % 256; // Random red intensity
            image[x][y].g = rand() % 256; // Random green intensity
            image[x][y].b = rand() % 256; // Random blue intensity
        }
    }
}

// Function to print ASCII art to console
void printAsciiArt() {
    printf("\n=======================\n");
    printf("      ASCII Art!\n");
    printf("=======================\n");

    for (int y = 0; y < IMG_HEIGHT; y++) {
        printf("%s\n", asciiArt[y]);
    }
}

int main() {
    srand(time(NULL));              // Seed the random number generator
    loadImage();                    // Load (simulated) image data
    convertImageToAscii(IMG_WIDTH, IMG_HEIGHT); // Convert to ASCII art
    printAsciiArt();                // Print ASCII art

    return 0;                       // Exit the program
}