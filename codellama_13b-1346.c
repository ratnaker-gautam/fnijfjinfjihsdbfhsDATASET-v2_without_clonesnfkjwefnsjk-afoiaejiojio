//Code Llama-13B DATASET v1.0 Category: Color Code Converter ; Style: lively
// A lively C Color Code Converter program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the RGB color structure
struct RGB {
    unsigned char r;
    unsigned char g;
    unsigned char b;
};

// Define the hexadecimal color structure
struct Hex {
    unsigned char r;
    unsigned char g;
    unsigned char b;
};

// Function to convert RGB to hexadecimal
void RGBtoHex(struct RGB rgb, struct Hex *hex) {
    hex->r = (rgb.r * 255) / 100;
    hex->g = (rgb.g * 255) / 100;
    hex->b = (rgb.b * 255) / 100;
}

// Function to convert hexadecimal to RGB
void HexToRGB(struct Hex hex, struct RGB *rgb) {
    rgb->r = (hex.r * 100) / 255;
    rgb->g = (hex.g * 100) / 255;
    rgb->b = (hex.b * 100) / 255;
}

int main() {
    // Initialize the RGB and hexadecimal structures
    struct RGB rgb = {255, 128, 0};
    struct Hex hex;

    // Convert RGB to hexadecimal
    RGBtoHex(rgb, &hex);

    // Print the hexadecimal color
    printf("Hexadecimal color: %02X%02X%02X\n", hex.r, hex.g, hex.b);

    // Convert hexadecimal to RGB
    HexToRGB(hex, &rgb);

    // Print the RGB color
    printf("RGB color: %d %d %d\n", rgb.r, rgb.g, rgb.b);

    return 0;
}