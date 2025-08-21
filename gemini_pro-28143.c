//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the RGB color structure
typedef struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} RGB;

// Define the HSV color structure
typedef struct {
    float hue;
    float saturation;
    float value;
} HSV;

// Convert RGB to HSV
void rgb_to_hsv(RGB rgb, HSV *hsv) {
    float r = rgb.red / 255.0;
    float g = rgb.green / 255.0;
    float b = rgb.blue / 255.0;

    float max = fmax(fmax(r, g), b);
    float min = fmin(fmin(r, g), b);
    float delta = max - min;

    hsv->value = max;

    if (delta == 0) {
        hsv->hue = 0;
        hsv->saturation = 0;
    } else {
        if (max == r) {
            hsv->hue = 60 * (g - b) / delta;
        } else if (max == g) {
            hsv->hue = 60 * (b - r) / delta + 120;
        } else {
            hsv->hue = 60 * (r - g) / delta + 240;
        }

        hsv->saturation = delta / max;
    }

    if (hsv->hue < 0) {
        hsv->hue += 360;
    }
}

// Convert HSV to RGB
void hsv_to_rgb(HSV hsv, RGB *rgb) {
    float h = hsv.hue / 60.0;
    float s = hsv.saturation;
    float v = hsv.value;

    int i = (int)h;
    float f = h - i;

    float p = v * (1 - s);
    float q = v * (1 - s * f);
    float t = v * (1 - s * (1 - f));

    switch (i) {
        case 0:
            rgb->red = v * 255;
            rgb->green = t * 255;
            rgb->blue = p * 255;
            break;
        case 1:
            rgb->red = q * 255;
            rgb->green = v * 255;
            rgb->blue = p * 255;
            break;
        case 2:
            rgb->red = p * 255;
            rgb->green = v * 255;
            rgb->blue = t * 255;
            break;
        case 3:
            rgb->red = p * 255;
            rgb->green = q * 255;
            rgb->blue = v * 255;
            break;
        case 4:
            rgb->red = t * 255;
            rgb->green = p * 255;
            rgb->blue = v * 255;
            break;
        case 5:
            rgb->red = v * 255;
            rgb->green = p * 255;
            rgb->blue = q * 255;
            break;
    }
}

// Print the color code
void print_color_code(RGB rgb, HSV hsv) {
    printf("RGB: (%d, %d, %d)\n", rgb.red, rgb.green, rgb.blue);
    printf("HSV: (%f, %f, %f)\n", hsv.hue, hsv.saturation, hsv.value);
}

int main() {
    // Create RGB color
    RGB rgb = {255, 0, 0};

    // Convert RGB to HSV
    HSV hsv;
    rgb_to_hsv(rgb, &hsv);

    // Print RGB and HSV color codes
    print_color_code(rgb, hsv);

    // Convert HSV to RGB
    RGB new_rgb;
    hsv_to_rgb(hsv, &new_rgb);

    // Print the new RGB color code
    printf("New RGB: (%d, %d, %d)\n", new_rgb.red, new_rgb.green, new_rgb.blue);

    return 0;
}