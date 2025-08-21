//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: visionary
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

// Convert RGB to HSL
void RGBtoHSL(RGB rgb, HSL *hsl) {
    // Get the minimum and maximum RGB values
    unsigned char min = rgb.red;
    if (rgb.green < min) min = rgb.green;
    if (rgb.blue < min) min = rgb.blue;
    unsigned char max = rgb.red;
    if (rgb.green > max) max = rgb.green;
    if (rgb.blue > max) max = rgb.blue;

    // Calculate the lightness
    hsl->lightness = (min + max) / 2;

    // Calculate the saturation
    if (min == max) {
        hsl->saturation = 0;
    } else if (hsl->lightness < 128) {
        hsl->saturation = (max - min) * 255 / (max + min);
    } else {
        hsl->saturation = (max - min) * 255 / (512 - max - min);
    }

    // Calculate the hue
    if (max == rgb.red) {
        hsl->hue = (rgb.green - rgb.blue) * 255 / (max - min);
    } else if (max == rgb.green) {
        hsl->hue = (rgb.blue - rgb.red) * 255 / (max - min) + 85;
    } else {
        hsl->hue = (rgb.red - rgb.green) * 255 / (max - min) + 171;
    }

    // Adjust the hue for negative values
    if (hsl->hue < 0) {
        hsl->hue += 255;
    }
}

// Convert HSL to RGB
void HSLtoRGB(HSL hsl, RGB *rgb) {
    // Calculate the intermediate values
    unsigned char m2;
    if (hsl.lightness < 128) {
        m2 = (hsl.lightness * 255) / 128;
    } else {
        m2 = (255 - hsl.lightness) * 255 / 127;
    }
    unsigned char m1 = m2 * (255 - hsl.saturation) / 255;
    unsigned char m3 = m1 + hsl.saturation;

    // Calculate the RGB values
    if (hsl.hue < 85) {
        rgb->red = m3;
        rgb->green = m1 + (m3 - m1) * hsl.hue / 85;
        rgb->blue = m1;
    } else if (hsl.hue < 171) {
        rgb->red = m1 + (m3 - m1) * (171 - hsl.hue) / 86;
        rgb->green = m3;
        rgb->blue = m1;
    } else {
        rgb->red = m1;
        rgb->green = m1 + (m3 - m1) * (255 - hsl.hue) / 84;
        rgb->blue = m3;
    }
}

// Main function
int main() {
    // Define the RGB and HSL colors
    RGB rgb = {255, 0, 0};
    HSL hsl;

    // Convert RGB to HSL
    RGBtoHSL(rgb, &hsl);

    // Print the HSL color
    printf("HSL: %d, %d, %d\n", hsl.hue, hsl.saturation, hsl.lightness);

    // Convert HSL to RGB
    HSLtoRGB(hsl, &rgb);

    // Print the RGB color
    printf("RGB: %d, %d, %d\n", rgb.red, rgb.green, rgb.blue);

    return 0;
}