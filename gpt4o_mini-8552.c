//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define MAX_COLOR_NAME_LENGTH 15
#define MAX_HEX_LENGTH 7

// Function to convert RGB to Hexadecimal
void rgbToHex(int r, int g, int b, char hexColor[MAX_HEX_LENGTH]) {
    snprintf(hexColor, MAX_HEX_LENGTH, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hexadecimal to RGB
int hexToRgb(const char *hexColor, int *r, int *g, int *b) {
    // Check if the hexColor starts with '#'
    if (hexColor[0] != '#' || strlen(hexColor) != 7) {
        return -1; // Invalid hex color
    }

    // Convert hex to decimal
    sscanf(hexColor + 1, "%02X%02X%02X", r, g, b);
    return 0; // Success
}

// Function that provides a color name based on RGB values
const char* getColorName(int r, int g, int b) {
    // Simple color mapping
    if (r == 255 && g == 0 && b == 0) return "Red";
    else if (r == 0 && g == 255 && b == 0) return "Green";
    else if (r == 0 && g == 0 && b == 255) return "Blue";
    else if (r == 255 && g == 255 && b == 0) return "Yellow";
    else if (r == 255 && g == 192 && b == 203) return "Pink";
    else if (r == 0 && g == 255 && b == 255) return "Cyan";
    else if (r == 255 && g == 165 && b == 0) return "Orange";
    else if (r == 128 && g == 0 && b == 128) return "Purple";
    else if (r == 255 && g == 255 && b == 255) return "White";
    else if (r == 0 && g == 0 && b == 0) return "Black";
    // If color doesn't match, return "Unknown".
    return "Unknown";
}

int main() {
    char hexColor[MAX_HEX_LENGTH];
    int r, g, b;

    // User prompt for RGB input
    printf("Enter the RGB values (0-255) separated by space (e.g., 255 0 0): ");
    if (scanf("%d %d %d", &r, &g, &b) != 3) {
        fprintf(stderr, "Invalid input. Please enter three integers.\n");
        return 1;
    }

    // Check RGB value constraints
    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        fprintf(stderr, "RGB values must be between 0 and 255.\n");
        return 1;
    }

    // Convert RGB to Hex
    rgbToHex(r, g, b, hexColor);
    printf("Hexadecimal representation: %s\n", hexColor);

    // Convert Hex back to RGB
    int r2, g2, b2;
    if (hexToRgb(hexColor, &r2, &g2, &b2) < 0) {
        fprintf(stderr, "Error converting hex to RGB.\n");
        return 1;
    }
    printf("Converted back to RGB: (%d, %d, %d)\n", r2, g2, b2);

    // Get the color name from RGB values
    const char *colorName = getColorName(r, g, b);
    printf("Color name: %s\n", colorName);

    return 0;
}