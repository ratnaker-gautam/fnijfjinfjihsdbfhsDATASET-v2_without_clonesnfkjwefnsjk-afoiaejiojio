//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

// Function to convert hex to RGB
void hexToRGB(const char* hex, int* r, int* g, int* b) {
    if (hex[0] == '#') {
        hex++; // Skip the '#'
    }
    sscanf(hex, "%02x%02x%02x", r, g, b);
}

// Function to convert RGB to hex
void rgbToHex(int r, int g, int b, char* hex) {
    sprintf(hex, "#%02x%02x%02x", r, g, b);
}

// Function to display the color in RGB format
void displayRGB(int r, int g, int b) {
    printf("RGB(%d, %d, %d)\n", r, g, b);
}

// Function to display the color in HEX format
void displayHex(const char* hex) {
    printf("Hex: %s\n", hex);
}

// Function to validate the hex string
int validateHex(const char* hex) {
    if (*hex != '#' && hex[0] != 0) {
        return 0; // Invalid if it doesn't start with '#' or if it's empty
    }
    if (*hex == '#') {
        hex++; // Skip the '#'
    }
    while (*hex) {
        if (!(((*hex >= '0' && *hex <= '9') || (*hex >= 'a' && *hex <= 'f') || (*hex >= 'A' && *hex <= 'F')))) {
            return 0; // Invalid character found
        }
        hex++;
    }
    return 1; // Valid
}

int main() {
    char hexColor[8];
    int red, green, blue;

    printf("Enter a color in Hex format (e.g. #FFFFFF): ");
    scanf("%s", hexColor);

    // Validate the hex color input
    if (!validateHex(hexColor)) {
        printf("Invalid hex color input! Please use a format like #RRGGBB\n");
        return 1;
    }

    // Convert hex to RGB
    hexToRGB(hexColor, &red, &green, &blue);
    printf("Converted to RGB: ");
    displayRGB(red, green, blue);

    // Convert RGB back to hex to demonstrate both conversions
    char convertedHex[8];
    rgbToHex(red, green, blue, convertedHex);
    printf("Converted back to Hex: ");
    displayHex(convertedHex);

    printf("Try some more colors! Type 'exit' when done.\n");

    while (1) {
        printf("\nEnter another Hex color (or type 'exit'): ");
        scanf("%s", hexColor);
        if (strcmp(hexColor, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        // Validate the hex color input again
        if (!validateHex(hexColor)) {
            printf("Invalid hex color input! Please use a format like #RRGGBB\n");
            continue;
        }

        // Convert hex to RGB
        hexToRGB(hexColor, &red, &green, &blue);
        printf("Converted to RGB: ");
        displayRGB(red, green, blue);

        // Convert RGB back to hex
        rgbToHex(red, green, blue, convertedHex);
        printf("Converted back to Hex: ");
        displayHex(convertedHex);
    }

    return 0;
}