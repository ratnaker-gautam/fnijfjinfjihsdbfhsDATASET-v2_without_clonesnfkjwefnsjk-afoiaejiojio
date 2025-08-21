//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
char* hex_to_rgb(const char* hex);
const char* rgb_to_hex(int r, int g, int b);
void print_color_conversion(const char* hex);
void print_rgb_conversion(int r, int g, int b);
void free_string(char* str);

// Main function to demonstrate color code conversion
int main() {
    char hexColor[8];
    int r, g, b;

    // Sample hex color for conversion
    strcpy(hexColor, "#FFFFFF");
    printf("Converting hex color: %s\n", hexColor);
    print_color_conversion(hexColor);

    // Sample RGB values for conversion
    r = 0; g = 255; b = 0;
    printf("Converting RGB color: R=%d, G=%d, B=%d\n", r, g, b);
    print_rgb_conversion(r, g, b);

    return 0;
}

// Function to convert hex color to RGB format
char* hex_to_rgb(const char* hex) {
    static char rgb[20]; // To hold the RGB string
    int r, g, b;

    // Check for valid hex format
    if (sscanf(hex, "#%02x%02x%02x", &r, &g, &b) != 3) {
        return NULL; // Invalid hex format
    }

    // Create the RGB string
    snprintf(rgb, sizeof(rgb), "R:%d, G:%d, B:%d", r, g, b);
    return rgb;
}

// Function to convert RGB values to hex format
const char* rgb_to_hex(int r, int g, int b) {
    // Allocate memory for the hex string
    char* hex = (char*)malloc(8 * sizeof(char));
    // Create the hex string
    snprintf(hex, 8, "#%02x%02x%02x", r, g, b);
    return hex; // Caller must free the memory
}

// Function to print color conversion from hex to RGB
void print_color_conversion(const char* hex) {
    char* rgb = hex_to_rgb(hex);
    if (rgb) {
        printf("RGB value: %s\n", rgb);
    } else {
        printf("Invalid hex color format!\n");
    }
}

// Function to print color conversion from RGB to hex
void print_rgb_conversion(int r, int g, int b) {
    const char* hex = rgb_to_hex(r, g, b);
    printf("Hex value: %s\n", hex);
    free((char*)hex); // Free the allocated memory for hex
}

// Utility function to handle dynamic string free operation (if needed)
void free_string(char* str) {
    if (str) {
        free(str);
    }
}