//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

// Function to convert hex color code to RGB
void hexToRGB(char* hex, int* r, int* g, int* b) {
    char* hex_copy = malloc(strlen(hex) + 1);
    strcpy(hex_copy, hex);

    // Check if the hex code is valid
    if (strlen(hex_copy) != 6 || hex_copy[0] != '#') {
        printf("Invalid hex color code: %s\n", hex_copy);
        free(hex_copy);
        return;
    }

    // Convert the hex code to RGB
    sscanf(hex_copy, "#%02x%02x%02x", r, g, b);

    free(hex_copy);
}

// Function to convert RGB color code to hex
char* RGBToHex(int r, int g, int b) {
    char* hex = malloc(7);
    sprintf(hex, "#%02x%02x%02x", r, g, b);
    return hex;
}

// Function to print a color swatch
void printColorSwatch(char* hex) {
    int r, g, b;
    hexToRGB(hex, &r, &g, &b);

    printf("Color Swatch for: %s\n", hex);
    printf("---------------------\n");
    printf("RGB: (%d, %d, %d)\n", r, g, b);
    printf("Hex: %s\n", hex);
    printf("\n");
}

int main() {
    // Create an array of hex color codes
    char* hex_codes[] = {
        "#FF0000",
        "#00FF00",
        "#0000FF",
        "#FFFFFF",
        "#000000"
    };

    // Print a color swatch for each hex color code
    for (int i = 0; i < 5; i++) {
        printColorSwatch(hex_codes[i]);
    }

    // Convert an RGB color code to hex
    int r = 255;
    int g = 0;
    int b = 0;
    char* hex = RGBToHex(r, g, b);

    // Print the converted hex color code
    printf("Converted Hex Color Code: %s\n", hex);

    return 0;
}