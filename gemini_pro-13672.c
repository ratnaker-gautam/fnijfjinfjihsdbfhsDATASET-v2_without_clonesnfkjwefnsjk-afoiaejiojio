//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// Define the RGB color structure
typedef struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} RGB;

// Define the HSL color structure
typedef struct {
    unsigned char hue;
    unsigned char saturation;
    unsigned char lightness;
} HSL;

// Convert an RGB color to an HSL color
HSL RGBtoHSL(RGB rgb) {
    HSL hsl;

    // Calculate the hue
    if (rgb.red == rgb.green && rgb.green == rgb.blue) {
        hsl.hue = 0;
    } else if (rgb.red >= rgb.green && rgb.red >= rgb.blue) {
        hsl.hue = 60 * ((rgb.green - rgb.blue) / (rgb.red - (rgb.green > rgb.blue ? rgb.green : rgb.blue)));
    } else if (rgb.green >= rgb.red && rgb.green >= rgb.blue) {
        hsl.hue = 60 * ((rgb.blue - rgb.red) / (rgb.green - (rgb.red > rgb.blue ? rgb.red : rgb.blue))) + 120;
    } else {
        hsl.hue = 60 * ((rgb.red - rgb.green) / (rgb.blue - (rgb.red > rgb.green ? rgb.red : rgb.green))) + 240;
    }

    // Calculate the saturation
    if (rgb.red == rgb.green && rgb.green == rgb.blue) {
        hsl.saturation = 0;
    } else {
        hsl.saturation = 100 * (1 - (3.0 * rgb.blue / (rgb.red + rgb.green + rgb.blue)));
    }

    // Calculate the lightness
    hsl.lightness = 100 * ((rgb.red + rgb.green + rgb.blue) / 765);

    return hsl;
}

// Convert an HSL color to an RGB color
RGB HSLtoRGB(HSL hsl) {
    RGB rgb;

    unsigned char c = hsl.lightness * hsl.saturation / 100;
    unsigned char x = c * (1 - abs((hsl.hue / 60) % 2 - 1));
    unsigned char m = hsl.lightness - c;

    if (hsl.hue >= 0 && hsl.hue < 60) {
        rgb.red = c;
        rgb.green = x;
        rgb.blue = 0;
    } else if (hsl.hue >= 60 && hsl.hue < 120) {
        rgb.red = x;
        rgb.green = c;
        rgb.blue = 0;
    } else if (hsl.hue >= 120 && hsl.hue < 180) {
        rgb.red = 0;
        rgb.green = c;
        rgb.blue = x;
    } else if (hsl.hue >= 180 && hsl.hue < 240) {
        rgb.red = 0;
        rgb.green = x;
        rgb.blue = c;
    } else if (hsl.hue >= 240 && hsl.hue < 300) {
        rgb.red = x;
        rgb.green = 0;
        rgb.blue = c;
    } else {
        rgb.red = c;
        rgb.green = 0;
        rgb.blue = x;
    }

    rgb.red += m;
    rgb.green += m;
    rgb.blue += m;

    return rgb;
}

// Print an RGB color
void printRGB(RGB rgb) {
    printf("RGB(%u, %u, %u)\n", rgb.red, rgb.green, rgb.blue);
}

// Print an HSL color
void printHSL(HSL hsl) {
    printf("HSL(%u, %u, %u)\n", hsl.hue, hsl.saturation, hsl.lightness);
}

// Main function
int main() {
    // Create an RGB color
    RGB rgb = {255, 0, 0};

    // Convert the RGB color to an HSL color
    HSL hsl = RGBtoHSL(rgb);

    // Print the RGB color
    printRGB(rgb);

    // Print the HSL color
    printHSL(hsl);

    // Convert the HSL color back to an RGB color
    rgb = HSLtoRGB(hsl);

    // Print the RGB color
    printRGB(rgb);

    return 0;
}