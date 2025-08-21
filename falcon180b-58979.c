//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: calm
#include <stdio.h>

// Define a structure for a color
typedef struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} Color;

// Function to set a color
void setColor(Color *color, unsigned char red, unsigned char green, unsigned char blue) {
    color->red = red;
    color->green = green;
    color->blue = blue;
}

// Function to print a color
void printColor(Color color) {
    printf("Red: %d, Green: %d, Blue: %d\n", color.red, color.green, color.blue);
}

// Function to add two colors
Color addColors(Color color1, Color color2) {
    Color result;
    result.red = color1.red + color2.red;
    result.green = color1.green + color2.green;
    result.blue = color1.blue + color2.blue;
    return result;
}

// Function to multiply a color by a factor
Color multiplyColor(Color color, unsigned char factor) {
    Color result;
    result.red = color.red * factor;
    result.green = color.green * factor;
    result.blue = color.blue * factor;
    return result;
}

int main() {
    // Define two colors
    Color color1, color2;
    setColor(&color1, 10, 20, 30);
    setColor(&color2, 40, 50, 60);

    // Print the colors
    printf("Color 1: ");
    printColor(color1);
    printf("Color 2: ");
    printColor(color2);

    // Add the colors
    Color result = addColors(color1, color2);
    printf("Result of addition: ");
    printColor(result);

    // Multiply color 1 by 2
    Color multipliedColor = multiplyColor(color1, 2);
    printf("Multiplied color 1 by 2: ");
    printColor(multipliedColor);

    return 0;
}