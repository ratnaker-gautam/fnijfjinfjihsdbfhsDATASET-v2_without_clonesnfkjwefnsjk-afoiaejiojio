//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Struct to hold RGB values */
typedef struct {
    int r;
    int g;
    int b;
} RGB;

/* Struct to hold HEX values */
typedef struct {
    char hex[7];  // 6 characters for HEX + 1 for null-terminator
} HEX;

/* Function to convert RGB to HEX */
void rgbToHex(RGB rgb, HEX *hex) {
    sprintf(hex->hex, "%02X%02X%02X", rgb.r, rgb.g, rgb.b);
}

/* Function to convert HEX to RGB */
void hexToRgb(HEX hex, RGB *rgb) {
    sscanf(hex.hex, "%2X%2X%2X", &rgb->r, &rgb->g, &rgb->b);
}

/* Function to validate if a HEX color code is valid */
int isValidHex(const char *hexStr) {
    if (strlen(hexStr) != 6) {
        return 0; // Invalid length
    }
    for (int i = 0; i < 6; i++) {
        if (!((hexStr[i] >= '0' && hexStr[i] <= '9') ||
              (hexStr[i] >= 'A' && hexStr[i] <= 'F') ||
              (hexStr[i] >= 'a' && hexStr[i] <= 'f'))) {
            return 0; // Invalid character
        }
    }
    return 1; // Valid HEX
}

/* Function to display RGB values */
void displayRGB(RGB rgb) {
    printf("RGB: (%d, %d, %d)\n", rgb.r, rgb.g, rgb.b);
}

/* Function to display HEX values */
void displayHEX(HEX hex) {
    printf("HEX: #%s\n", hex.hex);
}

/* Main function to demonstrate conversions */
int main() {
    /* Sample RGB and HEX values */
    RGB rgbColor;
    HEX hexColor;

    printf("Color Code Converter\n");
    printf("---------------------\n");

    /* Input RGB value */
    printf("Enter RGB values (0-255) separated by spaces (R G B): ");
    if (scanf("%d %d %d", &rgbColor.r, &rgbColor.g, &rgbColor.b) != 3) {
        fprintf(stderr, "Error: Invalid RGB input.\n");
        return EXIT_FAILURE;
    }

    /* Validate RGB input */
    if (rgbColor.r < 0 || rgbColor.r > 255 ||
        rgbColor.g < 0 || rgbColor.g > 255 ||
        rgbColor.b < 0 || rgbColor.b > 255) {
        fprintf(stderr, "Error: RGB values must be between 0 and 255.\n");
        return EXIT_FAILURE;
    }

    /* Convert RGB to HEX */
    rgbToHex(rgbColor, &hexColor);
    displayHEX(hexColor);

    /* Input HEX value */
    printf("Enter HEX color code (6 characters): ");
    char hexInput[7];
    scanf("%6s", hexInput); // Limit to 6 characters to avoid buffer overflow

    /* Validate HEX input */
    if (!isValidHex(hexInput)) {
        fprintf(stderr, "Error: Invalid HEX color code.\n");
        return EXIT_FAILURE;
    }

    /* Set hex struct and convert to RGB */
    strcpy(hexColor.hex, hexInput);
    hexToRgb(hexColor, &rgbColor);

    /* Display the converted RGB values */
    displayRGB(rgbColor);

    return EXIT_SUCCESS;
}