//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_LENGTH 7

// Function to convert RGB values to Hex
void rgbToHex(int r, int g, int b, char hex[MAX_COLOR_LENGTH]) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hex to RGB values
int hexToRgb(const char *hex, int *r, int *g, int *b) {
    if (hex[0] != '#' || strlen(hex) != 7) {
        return -1; // Incorrect format
    }

    sscanf(hex + 1, "%02X%02X%02X", r, g, b);
    return 0;
}

// Function to validate color input
int validateColorInput(const char *color) {
    if (color[0] != '#' || strlen(color) != 7) {
        return 0; // Invalid input
    }
    for (int i = 1; i < 7; i++) {
        if (!((color[i] >= '0' && color[i] <= '9') ||
              (color[i] >= 'A' && color[i] <= 'F') ||
              (color[i] >= 'a' && color[i] <= 'f'))) {
            return 0; // Invalid hex character
        }
    }
    return 1; // Valid input
}

int main() {
    char hexColor[MAX_COLOR_LENGTH];
    int r, g, b;
    char choice;

    printf("Welcome to Color Code Converter!\n");
    printf("1. Convert RGB to Hex\n");
    printf("2. Convert Hex to RGB\n");
    printf("Choose an option (1/2): ");
    scanf(" %c", &choice);

    switch(choice) {
        case '1':
            // RGB to Hex conversion
            printf("Enter RGB values (0-255) separated by spaces (e.g., 255 0 0): ");
            scanf("%d %d %d", &r, &g, &b);
            if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
                printf("Error: RGB values must be between 0 and 255.\n");
            } else {
                rgbToHex(r, g, b, hexColor);
                printf("Hex Color Code: %s\n", hexColor);
            }
            break;
        
        case '2':
            // Hex to RGB conversion
            printf("Enter a Hex color code (e.g., #FF5733): ");
            scanf("%s", hexColor);
            if (!validateColorInput(hexColor)) {
                printf("Error: Invalid Hex color format.\n");
            } else {
                if (hexToRgb(hexColor, &r, &g, &b) == 0) {
                    printf("RGB Values: R=%d, G=%d, B=%d\n", r, g, b);
                } else {
                    printf("Error: Could not convert Hex to RGB.\n");
                }
            }
            break;

        default:
            printf("Error: Invalid option chosen.\n");
    }

    printf("Thank you for using the Color Code Converter. Goodbye!\n");
    return 0;
}