//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: complete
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

    float max = fmax(r, fmax(g, b));
    float min = fmin(r, fmin(g, b));
    float delta = max - min;

    // Calculate hue
    if (delta == 0) {
        hsv->hue = 0;
    } else if (max == r) {
        hsv->hue = fmod((g - b) / delta, 6.0);
    } else if (max == g) {
        hsv->hue = (b - r) / delta + 2.0;
    } else {
        hsv->hue = (r - g) / delta + 4.0;
    }
    hsv->hue *= 60.0;

    // Calculate saturation
    if (max == 0) {
        hsv->saturation = 0;
    } else {
        hsv->saturation = delta / max;
    }

    // Calculate value
    hsv->value = max;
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
void print_color_code(RGB rgb) {
    printf("#%02x%02x%02x", rgb.red, rgb.green, rgb.blue);
}

// Get the color code from the user
void get_color_code(RGB *rgb) {
    char input[7];
    printf("Enter the color code (e.g. #FFFFFF): ");
    scanf("%s", input);

    sscanf(input, "#%02x%02x%02x", &rgb->red, &rgb->green, &rgb->blue);
}

// Main function
int main() {
    // Get the color code from the user
    RGB rgb;
    get_color_code(&rgb);

    // Convert RGB to HSV
    HSV hsv;
    rgb_to_hsv(rgb, &hsv);

    // Print the HSV color code
    printf("HSV: %.1f, %.1f, %.1f\n", hsv.hue, hsv.saturation, hsv.value);

    // Convert HSV to RGB
    RGB rgb2;
    hsv_to_rgb(hsv, &rgb2);

    // Print the RGB color code
    printf("RGB: ");
    print_color_code(rgb2);
    printf("\n");

    return 0;
}