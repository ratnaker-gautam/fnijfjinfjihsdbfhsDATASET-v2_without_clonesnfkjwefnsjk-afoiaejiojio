//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void rgbToHex(int r, int g, int b, char hex[7]) {
    sprintf(hex, "%02X%02X%02X", r, g, b);
}

void hexToRgb(const char hex[7], int *r, int *g, int *b) {
    sscanf(hex, "%2X%2X%2X", r, g, b);
}

void printColor(int r, int g, int b) {
    printf("Your RGB color: (%d, %d, %d)\n", r, g, b);
}

void printHexColor(const char hex[7]) {
    printf("Your HEX color: #%s\n", hex);
}

int isValidHex(const char hex[7]) {
    if (hex[0] == '\0' || strlen(hex) != 6) {
        return 0; // Invalid length
    }
    for (int i = 0; i < 6; ++i) {
        if (!isxdigit(hex[i])) {
            return 0; // Not a valid hex digit
        }
    }
    return 1; // Valid hex color
}

int main() {
    int choice;
    printf("Welcome to the C Color Code Converter!\n");
    printf("1. Convert RGB to HEX\n");
    printf("2. Convert HEX to RGB\n");
    printf("Please enter your choice (1 or 2): ");
    
    scanf("%d", &choice);
    
    if (choice == 1) {
        // RGB to HEX Conversion
        int r, g, b;
        printf("Enter R (0-255): ");
        scanf("%d", &r);
        printf("Enter G (0-255): ");
        scanf("%d", &g);
        printf("Enter B (0-255): ");
        scanf("%d", &b);

        if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
            printf("Error: RGB values must be in the range 0-255.\n");
            return 1;
        }

        char hex[7];
        rgbToHex(r, g, b, hex);
        printHexColor(hex);
    
    } else if (choice == 2) {
        // HEX to RGB Conversion
        char hex[7];
        printf("Enter HEX color code (6 characters, e.g. FF5733): ");
        scanf("%s", hex);
        
        if (!isValidHex(hex)) {
            printf("Error: Invalid HEX color code. Please ensure it's 6 hex digits.\n");
            return 1;
        }

        int r, g, b;
        hexToRgb(hex, &r, &g, &b);
        printColor(r, g, b);
    
    } else {
        printf("Error: Invalid choice. Please select 1 or 2.\n");
        return 1;
    }

    printf("Thank you for using the C Color Code Converter!\n");
    return 0;
}