//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// This array stores a palette of colors known to the great detective Holmes.
const char* colorPalette[][2] = {
    {"red", "\033[31m"},
    {"green", "\033[32m"},
    {"yellow", "\033[33m"},
    {"blue", "\033[34m"},
    {"magenta", "\033[35m"},
    {"cyan", "\033[36m"},
    {"white", "\033[37m"},
    {"reset", "\033[0m"}
};

// Function to retrieve the ANSI color code based on the color name provided.
const char* getColorCode(const char* colorName) {
    for (int i = 0; i < sizeof(colorPalette) / sizeof(colorPalette[0]); i++) {
        if (strcmp(colorName, colorPalette[i][0]) == 0) {
            return colorPalette[i][1];
        }
    }
    return colorPalette[7][1]; // Default to reset color if not found
}

// Function to perform the conversion from hex to RGB along with its color representation
void hexToRGB(const char* hex, int* r, int* g, int* b) {
    if (hex[0] == '#') {
        hex++; // Move past the '#' symbol
    }
    
    sscanf(hex, "%02x%02x%02x", r, g, b);
}

// A function to output the color representation based on the RGB values
void displayColor(int r, int g, int b) {
    printf("The detected RGB values are (%d, %d, %d).\n", r, g, b);
    printf("This translates into ANSI color representation: \033[38;2;%d;%d;%dm███\033[0m\n", r, g, b);
}

// This function serves the role of our deductive reasoning in determining the color's name
const char* nameColor(int r, int g, int b) {
    if (r > g && r > b) return "red";         // Predominantly red
    if (g > r && g > b) return "green";       // Predominantly green
    if (b > r && b > g) return "blue";        // Predominantly blue
    if (r == g && g == b) return "gray";      // Achromatic grey
    return "unknown";                          // If we can't deduce
}

int main() {
    char hexColor[8];
    int red, green, blue;

    printf("Gentle reader, provide a hex color code (e.g., #FF5733): ");
    scanf("%s", hexColor);
    
    hexToRGB(hexColor, &red, &green, &blue);

    // Determine and print the name and RGB values of the color
    const char* detectedColorName = nameColor(red, green, blue);
    printf("Upon careful observation, your color, %s, maps to: ", detectedColorName);
    displayColor(red, green, blue);
    
    // Also provide the ANSI terminal code representation of the color
    const char* ansiCode = getColorCode(detectedColorName);
    printf("The ANSI color code for this is: %s\n", ansiCode);
    
    // Walk through all the known colors and their codes for the readers' interest
    printf("\nKnown colors and their codes:\n");
    
    for (int i = 0; i < sizeof(colorPalette) / sizeof(colorPalette[0]); i++) {
        printf("%s: %s\n", colorPalette[i][0], colorPalette[i][1]);
    }
    
    // Resetting to default color
    printf("\nReturning to default color.\n");
    printf("\033[0m");

    return 0;
}