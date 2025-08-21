//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: introspective
#include <stdio.h>

// Function to convert RGB to Hex
void rgbToHex(int r, int g, int b, char* hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hex to RGB
int hexToRgb(const char* hex, int* r, int* g, int* b) {
    return sscanf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to check if a character is a valid hex digit
int isValidHexChar(char c) {
    return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f');
}

// Function to validate hex color code length and format
int isValidHexCode(const char* hex) {
    // Check if the string is of valid length
    if (hex[0] != '#' || (strlen(hex) != 7 && strlen(hex) != 4)) {
        return 0; // Invalid length
    }

    // Check if all characters in the hex code are valid hex characters
    for (int i = 1; i < strlen(hex); i++) {
        if (!isValidHexChar(hex[i])) {
            return 0; // Invalid character found
        }
    }
    return 1; // Valid hex code
}

// Function to identify the color name based on RGB values
const char* getColorName(int r, int g, int b) {
    if (r == 255 && g == 0 && b == 0) return "Red";
    if (r == 0 && g == 255 && b == 0) return "Green";
    if (r == 0 && g == 0 && b == 255) return "Blue";
    if (r == 255 && g == 255 && b == 0) return "Yellow";
    if (r == 255 && g == 0 && b == 255) return "Magenta";
    if (r == 0 && g == 255 && b == 255) return "Cyan";
    if (r == 0 && g == 0 && b == 0) return "Black";
    if (r == 255 && g == 255 && b == 255) return "White";
    return "Unknown Color";
}

int main() {
    char hexColor[8]; // To store hex color code
    int r, g, b; // To store RGB values

    printf("Welcome to the Color Code Converter!\n");
    printf("You can convert RGB to Hex and Hex to RGB.\n");
    
    // RGB to Hex Conversion
    printf("\nEnter RGB values (0-255) separated by spaces: ");
    if (scanf("%d %d %d", &r, &g, &b) == 3) {
        if ((r >= 0 && r <= 255) && (g >= 0 && g <= 255) && (b >= 0 && b <= 255)) {
            rgbToHex(r, g, b, hexColor);
            printf("The Hex color code for RGB(%d, %d, %d) is: %s\n", r, g, b, hexColor);
            printf("This color is known as: %s\n", getColorName(r, g, b));
        } else {
            printf("Error: RGB values must be between 0 and 255.\n");
        }
    } else {
        printf("Invalid input. Please enter three integers for RGB values.\n");
    }

    // Hex to RGB Conversion
    printf("\nEnter a Hex color code: ");
    scanf("%s", hexColor);
    
    if (isValidHexCode(hexColor)) {
        if (strlen(hexColor) == 7) {
            hexToRgb(hexColor, &r, &g, &b);
        } else if (strlen(hexColor) == 4) { // For short hex code
            r = (hexColor[1] >= 'A' ? (hexColor[1] - 'A' + 10) * 16 : (hexColor[1] - '0') * 16);
            g = (hexColor[2] >= 'A' ? (hexColor[2] - 'A' + 10) * 16 : (hexColor[2] - '0') * 16);
            b = (hexColor[3] >= 'A' ? (hexColor[3] - 'A' + 10) * 16 : (hexColor[3] - '0') * 16);
            r = r + (hexColor[1] >= 'A' ? hexColor[1] - 'A' + 10 : hexColor[1] - '0');
            g = g + (hexColor[2] >= 'A' ? hexColor[2] - 'A' + 10 : hexColor[2] - '0');
            b = b + (hexColor[3] >= 'A' ? hexColor[3] - 'A' + 10 : hexColor[3] - '0');
        }
        printf("The RGB value for Hex %s is: (%d, %d, %d)\n", hexColor, r, g, b);
        printf("This color is known as: %s\n", getColorName(r, g, b));
    } else {
        printf("Error: Invalid Hex color code.\n");
    }

    return 0;
}