//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 20
#define RGB_MAX 255

typedef struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} RGB;

typedef struct {
    char hex[7]; // To store hex color code, e.g., '#FFFFFF'
    RGB rgb; // To store RGB values
} Color;

// Function prototypes
void hexToRgb(const char *hex, RGB *rgb);
void rgbToHex(const RGB *rgb, char *hex);
int isValidHex(const char *hex);
void printColorInfo(const Color *color);

int main() {
    char choice[MAX_INPUT_LENGTH];
    Color color;

    printf("Color Code Converter\n");
    printf("=====================\n");
    printf("Choose an option:\n");
    printf("1. Convert Hex to RGB\n");
    printf("2. Convert RGB to Hex\n");
    printf("Your choice: ");
    
    fgets(choice, MAX_INPUT_LENGTH, stdin);
    
    if (strcmp(choice, "1\n") == 0) {
        printf("Enter a Hex Color Code (e.g., #FF5733): ");
        fgets(color.hex, sizeof(color.hex), stdin);
        color.hex[strcspn(color.hex, "\n")] = '\0'; // Remove newline
        
        if (isValidHex(color.hex)) {
            hexToRgb(color.hex, &color.rgb);
            printf("RGB Value: (%d, %d, %d)\n", color.rgb.red, color.rgb.green, color.rgb.blue);
        } else {
            printf("Invalid Hex Color Code.\n");
        }
    } else if (strcmp(choice, "2\n") == 0) {
        printf("Enter RGB Color Values (e.g., 255 87 51): ");
        int r, g, b;
        scanf("%d %d %d", &r, &g, &b);
        
        if (r >= 0 && r <= RGB_MAX && g >= 0 && g <= RGB_MAX && b >= 0 && b <= RGB_MAX) {
            color.rgb.red = (unsigned char)r;
            color.rgb.green = (unsigned char)g;
            color.rgb.blue = (unsigned char)b;
            
            rgbToHex(&color.rgb, color.hex);
            printf("Hex Value: %s\n", color.hex);
        } else {
            printf("Invalid RGB Values. Each value must be between 0 and 255.\n");
        }
    } else {
        printf("Invalid choice. Please run the program again.\n");
    }

    return 0;
}

// This function converts a Hex color code to its RGB representation.
void hexToRgb(const char *hex, RGB *rgb) {
    if (hex[0] == '#') {
        sscanf(hex + 1, "%2hhx%2hhx%2hhx", &rgb->red, &rgb->green, &rgb->blue);
    } else {
        sscanf(hex, "%2hhx%2hhx%2hhx", &rgb->red, &rgb->green, &rgb->blue);
    }
}

// This function converts RGB values to a Hex color code.
void rgbToHex(const RGB *rgb, char *hex) {
    sprintf(hex, "#%02X%02X%02X", rgb->red, rgb->green, rgb->blue);
}

// This function checks if the provided string is a valid hex color code.
int isValidHex(const char *hex) {
    if (strlen(hex) != 7 || hex[0] != '#') return 0; // Valid length and format
    for (int i = 1; i < 7; i++) {
        if (!((hex[i] >= '0' && hex[i] <= '9') || 
               (hex[i] >= 'A' && hex[i] <= 'F') || 
               (hex[i] >= 'a' && hex[i] <= 'f'))) {
            return 0; // Invalid character
        }
    }
    return 1; // Valid hex code
}

// This function prints the color information of the color object.
void printColorInfo(const Color *color) {
    printf("Color Information:\n");
    printf("HEX: %s\n", color->hex);
    printf("RGB: (%d, %d, %d)\n", color->rgb.red, color->rgb.green, color->rgb.blue);
}