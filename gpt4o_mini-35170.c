//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert RGB values to Hexadecimal color code
void rgbToHex(int r, int g, int b, char *hexColor) {
    sprintf(hexColor, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hexadecimal color code to RGB values
void hexToRgb(const char *hexColor, int *r, int *g, int *b) {
    if (hexColor[0] == '#') {
        sscanf(hexColor + 1, "%02X%02X%02X", r, g, b);
    } else {
        sscanf(hexColor, "%02X%02X%02X", r, g, b);
    }
}

// Function to display the color based on RGB values
void displayColor(int r, int g, int b) {
    printf("\033[48;2;%d;%d;%dm", r, g, b); // Set background color using ANSI escape code
    printf("    "); // Print space that shows the set color
    printf("\033[0m\n"); // Reset to default color
}

// Function to print usage instructions
void printUsage() {
    printf("Color Code Converter\n");
    printf("Usage:\n");
    printf("1. Convert RGB to Hex: r2h R G B\n");
    printf("2. Convert Hex to RGB: h2r #XXXXXX\n");
    printf("Note: R, G, B should be in the range of 0-255.\n");
    printf("      XXXXXX is a 6-digit hexadecimal number.\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printUsage();
        return 1;
    }

    // RGB to Hexadecimal conversion
    if (strcmp(argv[1], "r2h") == 0) {
        if (argc != 5) {
            printUsage();
            return 1;
        }
        
        int r = atoi(argv[2]);
        int g = atoi(argv[3]);
        int b = atoi(argv[4]);
        
        if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
            printf("Error: RGB values must be in the range of 0-255.\n");
            return 1;
        }
        
        char hexColor[8];
        rgbToHex(r, g, b, hexColor);
        printf("RGB(%d, %d, %d) = %s\n", r, g, b, hexColor);
        displayColor(r, g, b);
    } 
    // Hexadecimal to RGB conversion
    else if (strcmp(argv[1], "h2r") == 0) {
        if (argc != 3) {
            printUsage();
            return 1;
        }
        
        int r, g, b;
        hexToRgb(argv[2], &r, &g, &b);
        printf("Hex %s = RGB(%d, %d, %d)\n", argv[2], r, g, b);
        displayColor(r, g, b);
    } 
    else {
        printUsage();
        return 1;
    }

    return 0;
}