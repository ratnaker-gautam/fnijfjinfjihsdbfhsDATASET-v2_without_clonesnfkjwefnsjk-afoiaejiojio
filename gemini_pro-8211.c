//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a color in RGB format
typedef struct {
    int red;
    int green;
    int blue;
} RGB;

// Structure to represent a color in HSV format
typedef struct {
    double hue;
    double saturation;
    double value;
} HSV;

// Function to convert RGB to HSV
void rgb_to_hsv(RGB rgb, HSV *hsv) {
    double r = rgb.red / 255.0;
    double g = rgb.green / 255.0;
    double b = rgb.blue / 255.0;

    double max = fmax(r, fmax(g, b));
    double min = fmin(r, fmin(g, b));
    double delta = max - min;

    // Calculate hue
    if (delta == 0) {
        hsv->hue = 0;
    } else if (r == max) {
        hsv->hue = 60 * fmod((g - b) / delta, 6);
    } else if (g == max) {
        hsv->hue = 60 * ((b - r) / delta + 2);
    } else {
        hsv->hue = 60 * ((r - g) / delta + 4);
    }

    // Calculate saturation
    if (max == 0) {
        hsv->saturation = 0;
    } else {
        hsv->saturation = delta / max;
    }

    // Calculate value
    hsv->value = max;
}

// Function to convert HSV to RGB
void hsv_to_rgb(HSV hsv, RGB *rgb) {
    double h = hsv.hue / 60.0;
    double s = hsv.saturation;
    double v = hsv.value;

    int i = (int)h;
    double f = h - i;

    double p = v * (1.0 - s);
    double q = v * (1.0 - s * f);
    double t = v * (1.0 - s * (1.0 - f));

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

// Main function
int main() {
    // Get the RGB color from the user
    RGB rgb;
    printf("Enter the RGB color (red, green, blue): ");
    scanf("%d %d %d", &rgb.red, &rgb.green, &rgb.blue);

    // Convert RGB to HSV
    HSV hsv;
    rgb_to_hsv(rgb, &hsv);

    // Print the HSV color
    printf("The HSV color (hue, saturation, value): %.2f, %.2f, %.2f\n", hsv.hue, hsv.saturation, hsv.value);

    // Convert HSV to RGB
    RGB new_rgb;
    hsv_to_rgb(hsv, &new_rgb);

    // Print the new RGB color
    printf("The new RGB color (red, green, blue): %d, %d, %d\n", new_rgb.red, new_rgb.green, new_rgb.blue);

    return 0;
}