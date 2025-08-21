//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the color code structure
typedef struct {
    char *name;
    char *hex;
} ColorCode;

// Define the color code array
ColorCode colorCodes[] = {
    {"Black", "#000000"},
    {"White", "#FFFFFF"},
    {"Red", "#FF0000"},
    {"Green", "#00FF00"},
    {"Blue", "#0000FF"},
    {"Yellow", "#FFFF00"},
    {"Magenta", "#FF00FF"},
    {"Cyan", "#00FFFF"},
    {"Orange", "#FFA500"},
    {"Purple", "#800080"},
    {"Brown", "#A52A2A"},
    {"Gray", "#808080"}
};

// Define the number of color codes
#define NUM_COLOR_CODES (sizeof(colorCodes) / sizeof(ColorCode))

// Print the color code array
void printColorCodes() {
    for (int i = 0; i < NUM_COLOR_CODES; i++) {
        printf("%s: %s\n", colorCodes[i].name, colorCodes[i].hex);
    }
}

// Get the color code by name
ColorCode *getColorCodeByName(char *name) {
    for (int i = 0; i < NUM_COLOR_CODES; i++) {
        if (strcmp(name, colorCodes[i].name) == 0) {
            return &colorCodes[i];
        }
    }

    return NULL;
}

// Get the color code by hex
ColorCode *getColorCodeByHex(char *hex) {
    for (int i = 0; i < NUM_COLOR_CODES; i++) {
        if (strcmp(hex, colorCodes[i].hex) == 0) {
            return &colorCodes[i];
        }
    }

    return NULL;
}

// Convert a color code to hex
char *convertColorCodeToHex(ColorCode *colorCode) {
    return colorCode->hex;
}

// Convert a hex color code to a color code
ColorCode *convertHexToColorCode(char *hex) {
    return getColorCodeByHex(hex);
}

// Main function
int main() {
    // Print the color code array
    printColorCodes();

    // Get the color code by name
    ColorCode *colorCode = getColorCodeByName("Blue");

    // Print the color code
    printf("The color code for Blue is: %s\n", colorCode->hex);

    // Convert the color code to hex
    char *hex = convertColorCodeToHex(colorCode);

    // Print the hex color code
    printf("The hex color code for Blue is: %s\n", hex);

    // Convert the hex color code to a color code
    colorCode = convertHexToColorCode(hex);

    // Print the color code
    printf("The color code for the hex color code %s is: %s\n", hex, colorCode->name);

    return 0;
}