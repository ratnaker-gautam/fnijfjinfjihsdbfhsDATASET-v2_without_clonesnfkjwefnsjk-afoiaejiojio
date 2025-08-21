//Code Llama-13B DATASET v1.0 Category: Color Code Converter ; Style: retro
/*
 * Retro C Color Code Converter
 *
 * This program converts a color code in a specific format to a different format.
 *
 * Author: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>

int main() {
    // Declare variables
    char color_code[8];
    int r, g, b;

    // Ask for color code
    printf("Enter color code (hex): ");
    scanf("%s", color_code);

    // Convert color code to RGB values
    sscanf(color_code, "%2x%2x%2x", &r, &g, &b);

    // Print RGB values
    printf("RGB: %d, %d, %d\n", r, g, b);

    // Convert RGB values to HSV values
    float h, s, v;
    rgb_to_hsv(r, g, b, &h, &s, &v);

    // Print HSV values
    printf("HSV: %f, %f, %f\n", h, s, v);

    return 0;
}

// Function to convert RGB to HSV
void rgb_to_hsv(int r, int g, int b, float *h, float *s, float *v) {
    float min, max, delta;
    min = r < g ? (r < b ? r : b) : (g < b ? g : b);
    max = r > g ? (r > b ? r : b) : (g > b ? g : b);
    delta = max - min;
    *v = max;
    if (delta == 0) {
        *h = 0;
        *s = 0;
    } else {
        *s = delta / max;
        if (r == max) {
            *h = (g - b) / delta;
        } else if (g == max) {
            *h = 2 + (b - r) / delta;
        } else {
            *h = 4 + (r - g) / delta;
        }
        *h *= 60;
        if (*h < 0) {
            *h += 360;
        }
    }
}