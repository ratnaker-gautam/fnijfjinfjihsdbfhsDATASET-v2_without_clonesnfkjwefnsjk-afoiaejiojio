//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: statistical
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int red;
    int green;
    int blue;
} RGB;

typedef struct {
    int cyan;
    int magenta;
    int yellow;
    int key; // Black
} CMYK;

// Function prototypes
RGB hexToRGB(const char *hex);
CMYK rgbToCMYK(RGB rgb);
void printRGB(RGB rgb);
void printCMYK(CMYK cmyk);

int main() {
    char hexColor[8]; // Hex color code input
    RGB rgbColor;
    CMYK cmykColor;

    printf("Welcome to the C Color Code Converter!\n");
    printf("Please enter a hex color code (e.g., #FF5733): ");
    scanf("%7s", hexColor); // Read user input
    
    // Convert HEX to RGB
    rgbColor = hexToRGB(hexColor);
    
    // Output RGB values
    printf("RGB Color:\n");
    printRGB(rgbColor);
    
    // Convert RGB to CMYK
    cmykColor = rgbToCMYK(rgbColor);
    
    // Output CMYK values
    printf("CMYK Color:\n");
    printCMYK(cmykColor);

    return 0;
}

// Converts a hex color code to RGB struct
RGB hexToRGB(const char *hex) {
    RGB rgbColor;
    if (hex[0] == '#') {
        sscanf(hex + 1, "%02x%02x%02x", &rgbColor.red, &rgbColor.green, &rgbColor.blue);
    } else {
        fprintf(stderr, "Invalid hex color code format. Make sure it starts with '#'.\n");
        exit(EXIT_FAILURE);
    }
    return rgbColor;
}

// Converts RGB values to CMYK format
CMYK rgbToCMYK(RGB rgb) {
    CMYK cmykColor;
    float r = rgb.red / 255.0;
    float g = rgb.green / 255.0;
    float b = rgb.blue / 255.0;

    float k = 1 - fmax(fmax(r, g), b);
    if (k < 1) {
        cmykColor.cyan = (1 - r - k) / (1 - k) * 100;
        cmykColor.magenta = (1 - g - k) / (1 - k) * 100;
        cmykColor.yellow = (1 - b - k) / (1 - k) * 100;
    } else {
        cmykColor.cyan = cmykColor.magenta = cmykColor.yellow = 0;
    }
    cmykColor.key = k * 100;

    return cmykColor;
}

// Prints RGB values
void printRGB(RGB rgb) {
    printf("Red: %d\n", rgb.red);
    printf("Green: %d\n", rgb.green);
    printf("Blue: %d\n", rgb.blue);
}

// Prints CMYK values
void printCMYK(CMYK cmyk) {
    printf("Cyan: %.2f%%\n", (float)cmyk.cyan);
    printf("Magenta: %.2f%%\n", (float)cmyk.magenta);
    printf("Yellow: %.2f%%\n", (float)cmyk.yellow);
    printf("Key (Black): %.2f%%\n", (float)cmyk.key);
}

/*
 * Statistical Analysis: 
 * The color inputs are analyzed based on the RGB and CMYK values, providing insight
 * into color mixing and representation.
 */
void colorStatistics(RGB rgb, CMYK cmyk) {
    printf("Color Analysis:\n");
    float intensity = (rgb.red + rgb.green + rgb.blue) / 765.0; // Normalized intensity
    printf("Normalized Intensity: %.2f\n", intensity);
    
    if (intensity > 0.5) {
        printf("This is a light color.\n");
    } else {
        printf("This is a dark color.\n");
    }

    printf("Dominant Color Component:\n");
    if (rgb.red > rgb.green && rgb.red > rgb.blue) {
        printf("Red is the dominant color.\n");
    } else if (rgb.green > rgb.red && rgb.green > rgb.blue) {
        printf("Green is the dominant color.\n");
    } else {
        printf("Blue is the dominant color.\n");
    }
}