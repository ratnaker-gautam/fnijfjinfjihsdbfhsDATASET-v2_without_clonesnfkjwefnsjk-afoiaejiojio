//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the RGB color space
typedef struct {
    double r;
    double g;
    double b;
} rgb;

// Define the HSL color space
typedef struct {
    double h;
    double s;
    double l;
} hsl;

// Convert RGB to HSL
hsl rgb_to_hsl(rgb color) {
    hsl hsl;

    // Calculate the maximum and minimum values of RGB
    double max = fmax(color.r, fmax(color.g, color.b));
    double min = fmin(color.r, fmin(color.g, color.b));

    // Calculate the hue
    if (max == min) {
        hsl.h = 0;
    } else if (max == color.r) {
        hsl.h = 60 * (color.g - color.b) / (max - min);
    } else if (max == color.g) {
        hsl.h = 60 * (color.b - color.r) / (max - min) + 120;
    } else {
        hsl.h = 60 * (color.r - color.g) / (max - min) + 240;
    }

    // Calculate the saturation
    if (max == 0) {
        hsl.s = 0;
    } else {
        hsl.s = (max - min) / max;
    }

    // Calculate the lightness
    hsl.l = (max + min) / 2;

    return hsl;
}

// Convert HSL to RGB
rgb hsl_to_rgb(hsl color) {
    rgb rgb;

    double chroma = (1 - fabs(2 * color.l - 1)) * color.s;
    double hue_prime = fmod(color.h / 60, 6);
    double x = chroma * (1 - fabs(fmod(hue_prime, 2) - 1));

    if (hue_prime < 1) {
        rgb.r = chroma;
        rgb.g = x;
        rgb.b = 0;
    } else if (hue_prime < 2) {
        rgb.r = x;
        rgb.g = chroma;
        rgb.b = 0;
    } else if (hue_prime < 3) {
        rgb.r = 0;
        rgb.g = chroma;
        rgb.b = x;
    } else if (hue_prime < 4) {
        rgb.r = 0;
        rgb.g = x;
        rgb.b = chroma;
    } else if (hue_prime < 5) {
        rgb.r = x;
        rgb.g = 0;
        rgb.b = chroma;
    } else {
        rgb.r = chroma;
        rgb.g = 0;
        rgb.b = x;
    }

    rgb.r += color.l - chroma / 2;
    rgb.g += color.l - chroma / 2;
    rgb.b += color.l - chroma / 2;

    return rgb;
}

// Print the RGB color in hexadecimal format
void print_rgb(rgb color) {
    printf("#%02x%02x%02x\n", (int) (color.r * 255), (int) (color.g * 255), (int) (color.b * 255));
}

// Print the HSL color in hexadecimal format
void print_hsl(hsl color) {
    printf("h=%02.2f s=%02.2f l=%02.2f\n", color.h, color.s, color.l);
}

int main() {
    // Create a random RGB color
    rgb color = {
        .r = (double) rand() / RAND_MAX,
        .g = (double) rand() / RAND_MAX,
        .b = (double) rand() / RAND_MAX,
    };

    // Convert the RGB color to HSL
    hsl hsl = rgb_to_hsl(color);

    // Print the RGB color in hexadecimal format
    printf("RGB: ");
    print_rgb(color);

    // Print the HSL color in hexadecimal format
    printf("HSL: ");
    print_hsl(hsl);

    return 0;
}