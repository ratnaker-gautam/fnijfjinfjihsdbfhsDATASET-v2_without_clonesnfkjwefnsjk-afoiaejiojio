//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HEX_LENGTH 7

void convertHexToRGB(const char *hex, int *r, int *g, int *b) {
    if (strlen(hex) != 7 || hex[0] != '#') {
        printf("Invalid hex color code format. Must be in the format #RRGGBB.\n");
        exit(EXIT_FAILURE);
    }
    sscanf(hex + 1, "%02x%02x%02x", r, g, b);
}

void displayRGB(int r, int g, int b) {
    printf("RGB Color: (R: %d, G: %d, B: %d)\n", r, g, b);
}

void displayColorName(int r, int g, int b) {
    if (r == 255 && g == 0 && b == 0) {
        printf("Color Name: Red\n");
    } else if (r == 0 && g == 255 && b == 0) {
        printf("Color Name: Green\n");
    } else if (r == 0 && g == 0 && b == 255) {
        printf("Color Name: Blue\n");
    } else if (r == 255 && g == 255 && b == 0) {
        printf("Color Name: Yellow\n");
    } else if (r == 255 && g == 165 && b == 0) {
        printf("Color Name: Orange\n");
    } else if (r == 75 && g == 0 && b == 130) {
        printf("Color Name: Indigo\n");
    } else if (r == 238 && g == 130 && b == 238) {
        printf("Color Name: Violet\n");
    } else if (r == 255 && g == 192 && b == 203) {
        printf("Color Name: Pink\n");
    } else {
        printf("Color Name: Not identified.\n");
    }
}

int main() {
    char hexColor[MAX_HEX_LENGTH];
    int r, g, b;

    printf("Welcome to the Color Code Converter!\n");
    printf("Please enter a hex color code (format: #RRGGBB): ");
    fgets(hexColor, MAX_HEX_LENGTH, stdin);

    // Remove newline character
    size_t length = strlen(hexColor);
    if (length > 0 && hexColor[length - 1] == '\n') {
        hexColor[length - 1] = '\0';
    }

    convertHexToRGB(hexColor, &r, &g, &b);
    displayRGB(r, g, b);
    displayColorName(r, g, b);

    return 0;
}