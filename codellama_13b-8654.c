//Code Llama-13B DATASET v1.0 Category: Color Code Converter ; Style: curious
#include <stdio.h>

int main() {
    // Declare variables
    int color_code, red, green, blue;

    // Prompt user for color code
    printf("Enter a color code (0-255): ");
    scanf("%d", &color_code);

    // Convert color code to RGB values
    red = color_code >> 16 & 255;
    green = color_code >> 8 & 255;
    blue = color_code & 255;

    // Print RGB values
    printf("Red: %d, Green: %d, Blue: %d\n", red, green, blue);

    // Convert RGB values to HSV values
    float hue, saturation, value;
    rgb_to_hsv(red, green, blue, &hue, &saturation, &value);

    // Print HSV values
    printf("Hue: %f, Saturation: %f, Value: %f\n", hue, saturation, value);

    return 0;
}

// Function to convert RGB to HSV
void rgb_to_hsv(int red, int green, int blue, float *hue, float *saturation, float *value) {
    // Calculate RGB values
    float r = red / 255.0;
    float g = green / 255.0;
    float b = blue / 255.0;

    // Calculate HSV values
    float max = r;
    if (g > max) max = g;
    if (b > max) max = b;
    float min = r;
    if (g < min) min = g;
    if (b < min) min = b;
    float diff = max - min;
    float sum = max + min;

    // Calculate hue
    if (diff == 0) {
        *hue = 0;
    } else if (max == r) {
        *hue = 60 * (g - b) / diff;
    } else if (max == g) {
        *hue = 60 * (b - r) / diff + 120;
    } else if (max == b) {
        *hue = 60 * (r - g) / diff + 240;
    }

    // Calculate saturation
    *saturation = diff / sum;

    // Calculate value
    *value = sum / 2;
}