//Code Llama-13B DATASET v1.0 Category: Color Code Converter ; Style: unmistakable
/*
 * Color Code Converter
 *
 * Converts between RGB and HEX color codes
 *
 * Usage:
 *  1. Compile the program with: gcc color_converter.c -o color_converter
 *  2. Run the program with: ./color_converter
 *  3. Enter a color code in RGB or HEX format
 *  4. Press enter to convert the color code
 *  5. The program will display the converted color code
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store RGB color values
typedef struct {
    int red;
    int green;
    int blue;
} rgb_t;

// Function to convert RGB to HEX
void rgb_to_hex(rgb_t rgb, char *hex) {
    // Convert RGB to HEX
    sprintf(hex, "#%02x%02x%02x", rgb.red, rgb.green, rgb.blue);
}

// Function to convert HEX to RGB
void hex_to_rgb(char *hex, rgb_t *rgb) {
    // Convert HEX to RGB
    sscanf(hex, "#%02x%02x%02x", &rgb->red, &rgb->green, &rgb->blue);
}

int main() {
    // Initialize variables
    rgb_t rgb;
    char hex[8];
    char input[8];

    // Print usage instructions
    printf("Enter a color code in RGB or HEX format: ");

    // Get input from user
    fgets(input, 8, stdin);

    // Check if input is RGB or HEX
    if (input[0] == '#') {
        // Convert HEX to RGB
        hex_to_rgb(input, &rgb);
    } else {
        // Convert RGB to HEX
        rgb_to_hex(rgb, hex);
    }

    // Print converted color code
    printf("Converted color code: %s\n", hex);

    return 0;
}