//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char name[20];
    int red;
    int green;
    int blue;
} Color;

void displayColor(Color color) {
    printf("Color Name: %s\n", color.name);
    printf("RGB: (%d, %d, %d)\n", color.red, color.green, color.blue);
}

void rgbToHex(Color color) {
    printf("Hexadecimal Code for %s: #%02X%02X%02X\n", color.name, color.red, color.green, color.blue);
}

void hexToRgb(const char *hex, Color *color) {
    if (sscanf(hex, "#%2x%2x%2x", &color->red, &color->green, &color->blue) == 3) {
        printf("RGB for Hex %s: (%d, %d, %d)\n", hex, color->red, color->green, color->blue);
    } else {
        printf("Invalid Hexadecimal Format.\n");
    }
}

int main() {
    Color colors[5] = {
        {"red", 255, 0, 0},
        {"green", 0, 255, 0},
        {"blue", 0, 0, 255},
        {"white", 255, 255, 255},
        {"black", 0, 0, 0}
    };
    
    printf("Welcome to the Color Code Converter!\n");
    printf("======================================\n\n");

    // Display predefined colors
    for (int i = 0; i < 5; i++) {
        displayColor(colors[i]);
        rgbToHex(colors[i]);
        printf("\n");
    }

    // User input for RGB to Hex conversion
    int r, g, b;
    printf("Enter RGB values (0-255) separated by spaces:\n");
    scanf("%d %d %d", &r, &g, &b);
    Color userColor = {"userColor", r, g, b};
    rgbToHex(userColor);
    printf("\n");

    // User input for Hex to RGB conversion
    char hexCode[8];
    printf("Enter Hexadecimal color code (e.g., #FF5733):\n");
    scanf("%s", hexCode);
    Color hexColor = {"hexColor", 0, 0, 0};
    hexToRgb(hexCode, &hexColor);
    printf("\n");
    
    printf("Thank you for using the Color Code Converter!\n");
    return 0;
}