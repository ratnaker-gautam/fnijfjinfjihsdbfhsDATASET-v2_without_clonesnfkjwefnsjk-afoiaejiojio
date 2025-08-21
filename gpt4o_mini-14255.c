//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: safe
#include <stdio.h>
#include <stdlib.h>

#define MAX_COLOR_NAME_LENGTH 20
#define MAX_HEX_LENGTH 7

typedef struct {
    char name[MAX_COLOR_NAME_LENGTH];
    int r; // Red component
    int g; // Green component
    int b; // Blue component
} Color;

// Function to convert a color name to its RGB components
int color_name_to_rgb(const char *color_name, int *r, int *g, int *b) {
    if (strcmp(color_name, "red") == 0) {
        *r = 255; *g = 0; *b = 0;
    } else if (strcmp(color_name, "green") == 0) {
        *r = 0; *g = 255; *b = 0;
    } else if (strcmp(color_name, "blue") == 0) {
        *r = 0; *g = 0; *b = 255;
    } else if (strcmp(color_name, "yellow") == 0) {
        *r = 255; *g = 255; *b = 0;
    } else if (strcmp(color_name, "cyan") == 0) {
        *r = 0; *g = 255; *b = 255;
    } else if (strcmp(color_name, "magenta") == 0) {
        *r = 255; *g = 0; *b = 255;
    } else if (strcmp(color_name, "white") == 0) {
        *r = 255; *g = 255; *b = 255;
    } else if (strcmp(color_name, "black") == 0) {
        *r = 0; *g = 0; *b = 0;
    } else {
        return 0; // Unknown color name
    }
    return 1; // Successful conversion
}

// Function to convert RGB to hex representation
void rgb_to_hex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert hex to RGB representation
int hex_to_rgb(const char *hex, int *r, int *g, int *b) {
    if (sscanf(hex, "#%02X%02X%02X", r, g, b) != 3) {
        return 0; // Invalid hex format
    }
    return 1; // Successful conversion
}

// Function to display the color information
void display_color_info(const char *color_name, int r, int g, int b) {
    char hex[MAX_HEX_LENGTH];
    rgb_to_hex(r, g, b, hex);
    printf("Color: %s\n", color_name);
    printf("RGB: (%d, %d, %d)\n", r, g, b);
    printf("Hex: %s\n", hex);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <color_name|hex_code>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int r, g, b;

    // Check if the input is a color name
    if (color_name_to_rgb(argv[1], &r, &g, &b)) {
        display_color_info(argv[1], r, g, b);
    } 
    // Check if the input is a hex value
    else if (hex_to_rgb(argv[1], &r, &g, &b)) {
        display_color_info(argv[1], r, g, b);
    } 
    else {
        printf("Unknown color name or invalid hex code: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}