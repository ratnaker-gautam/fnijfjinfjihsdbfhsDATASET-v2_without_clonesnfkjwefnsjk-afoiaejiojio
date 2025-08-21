//Code Llama-13B DATASET v1.0 Category: Color Code Converter ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a color
typedef struct {
    int red;
    int green;
    int blue;
} Color;

// Function to convert a color from RGB to hexadecimal
void rgb_to_hex(Color color) {
    int red = color.red;
    int green = color.green;
    int blue = color.blue;

    // Convert each color component to hexadecimal
    char red_hex[3];
    sprintf(red_hex, "%02X", red);
    char green_hex[3];
    sprintf(green_hex, "%02X", green);
    char blue_hex[3];
    sprintf(blue_hex, "%02X", blue);

    // Combine the hexadecimal values to form the hexadecimal color code
    char hex_code[7];
    sprintf(hex_code, "#%s%s%s", red_hex, green_hex, blue_hex);

    // Print the hexadecimal color code
    printf("The hexadecimal color code is: %s\n", hex_code);
}

// Function to convert a color from hexadecimal to RGB
void hex_to_rgb(char* hex_code) {
    // Remove the '#' character from the hexadecimal code
    char* hex_code_no_hash = &hex_code[1];

    // Convert the hexadecimal code to an integer
    int hex_value = strtol(hex_code_no_hash, NULL, 16);

    // Extract the red, green, and blue components from the integer
    int red = (hex_value & 0xFF0000) >> 16;
    int green = (hex_value & 0x00FF00) >> 8;
    int blue = hex_value & 0x0000FF;

    // Create a new color structure with the extracted components
    Color color = {red, green, blue};

    // Print the RGB color code
    printf("The RGB color code is: %d,%d,%d\n", color.red, color.green, color.blue);
}

int main() {
    // Initialize a color structure with the RGB values for a color
    Color color = {255, 0, 0};

    // Convert the color from RGB to hexadecimal
    rgb_to_hex(color);

    // Convert the color from hexadecimal to RGB
    hex_to_rgb("#FF0000");

    return 0;
}