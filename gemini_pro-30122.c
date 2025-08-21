//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a color
struct Color {
    int red;
    int green;
    int blue;
};

// Function to convert a hex string to a Color
struct Color hex_to_color(char *hex_string) {
    struct Color color;
    sscanf(hex_string, "%02x%02x%02x", &color.red, &color.green, &color.blue);
    return color;
}

// Function to convert a Color to a hex string
char *color_to_hex(struct Color color) {
    char *hex_string = malloc(7);
    sprintf(hex_string, "#%02x%02x%02x", color.red, color.green, color.blue);
    return hex_string;
}

// Function to convert a color name to a Color
struct Color name_to_color(char *color_name) {
    struct Color color;
    if (strcmp(color_name, "red") == 0) {
        color.red = 255;
        color.green = 0;
        color.blue = 0;
    } else if (strcmp(color_name, "green") == 0) {
        color.red = 0;
        color.green = 255;
        color.blue = 0;
    } else if (strcmp(color_name, "blue") == 0) {
        color.red = 0;
        color.green = 0;
        color.blue = 255;
    } else if (strcmp(color_name, "white") == 0) {
        color.red = 255;
        color.green = 255;
        color.blue = 255;
    } else if (strcmp(color_name, "black") == 0) {
        color.red = 0;
        color.green = 0;
        color.blue = 0;
    } else {
        color.red = 0;
        color.green = 0;
        color.blue = 0;
    }
    return color;
}

// Function to convert a Color to a color name
char *color_to_name(struct Color color) {
    char *color_name;
    if (color.red == 255 && color.green == 0 && color.blue == 0) {
        color_name = "red";
    } else if (color.red == 0 && color.green == 255 && color.blue == 0) {
        color_name = "green";
    } else if (color.red == 0 && color.green == 0 && color.blue == 255) {
        color_name = "blue";
    } else if (color.red == 255 && color.green == 255 && color.blue == 255) {
        color_name = "white";
    } else if (color.red == 0 && color.green == 0 && color.blue == 0) {
        color_name = "black";
    } else {
        color_name = "unknown";
    }
    return color_name;
}

// Function to test the color converter
void test_color_converter() {
    // Test hex to color conversion
    struct Color color1 = hex_to_color("#FF0000");
    printf("Hex string: #FF0000, Color: (%d, %d, %d)\n", color1.red, color1.green, color1.blue);

    // Test color to hex conversion
    char *hex_string1 = color_to_hex(color1);
    printf("Color: (%d, %d, %d), Hex string: %s\n", color1.red, color1.green, color1.blue, hex_string1);

    // Test color name to color conversion
    struct Color color2 = name_to_color("blue");
    printf("Color name: blue, Color: (%d, %d, %d)\n", color2.red, color2.green, color2.blue);

    // Test color to color name conversion
    char *color_name2 = color_to_name(color2);
    printf("Color: (%d, %d, %d), Color name: %s\n", color2.red, color2.green, color2.blue, color_name2);

    // Free allocated memory
    free(hex_string1);
}

int main() {
    // Test the color converter
    test_color_converter();

    return 0;
}