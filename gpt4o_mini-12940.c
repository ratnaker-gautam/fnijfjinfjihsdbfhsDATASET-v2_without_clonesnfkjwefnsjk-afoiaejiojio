//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define MAX_COLOR_NAME_LENGTH 50
#define RGB_MAX 255

// Structure to hold RGB values
typedef struct {
    int red;
    int green;
    int blue;
} RGB;

// Function Prototypes
void rgbToHex(RGB rgb, char* hex);
void hexToRgb(const char* hex, RGB* rgb);
void displayColor(RGB rgb);

int main() {
    // Initialize color variables
    RGB rgbColor;
    char hexColor[7]; // #RRGGBB format
    
    // User input for RGB values
    printf("Enter the Red component (0-255): ");
    scanf("%d", &rgbColor.red);
    if (rgbColor.red < 0 || rgbColor.red > RGB_MAX) {
        printf("Error: Red value out of bounds\n");
        return -1;
    }
    
    printf("Enter the Green component (0-255): ");
    scanf("%d", &rgbColor.green);
    if (rgbColor.green < 0 || rgbColor.green > RGB_MAX) {
        printf("Error: Green value out of bounds\n");
        return -1;
    }
    
    printf("Enter the Blue component (0-255): ");
    scanf("%d", &rgbColor.blue);
    if (rgbColor.blue < 0 || rgbColor.blue > RGB_MAX) {
        printf("Error: Blue value out of bounds\n");
        return -1;
    }

    // Convert RGB to Hex
    rgbToHex(rgbColor, hexColor);
    printf("Hexadecimal Color Code: #%s\n", hexColor);
    printf("The color representation:\n");
    displayColor(rgbColor);
    
    // User input for hexadecimal value
    printf("Enter a hexadecimal color code (without #, e.g., FF5733): ");
    char inputHex[7];
    scanf("%s", inputHex);
    
    // Convert Hex to RGB
    RGB convertedRgb;
    hexToRgb(inputHex, &convertedRgb);
    printf("RGB representation: (%d, %d, %d)\n", convertedRgb.red, convertedRgb.green, convertedRgb.blue);
    
    return 0;
}

// Function to convert RGB to Hexadecimal string
void rgbToHex(RGB rgb, char* hex) {
    snprintf(hex, 7, "%02X%02X%02X", rgb.red, rgb.green, rgb.blue);
}

// Function to convert Hexadecimal string to RGB
void hexToRgb(const char* hex, RGB* rgb) {
    if (hex[0] == '#') {
        hex++; // Skip the '#' character
    }
    sscanf(hex, "%2X%2X%2X", &rgb->red, &rgb->green, &rgb->blue);
}

// Function to display the color
void displayColor(RGB rgb) {
    printf("Displaying color with RGB values (%d, %d, %d):\n", rgb.red, rgb.green, rgb.blue);
    
    // Simple visualization using ASCII
    for (int i = 0; i < 10; i++) {
        printf("\033[48;2;%d;%d;%dm \033[m", rgb.red, rgb.green, rgb.blue);
        printf(" ");
    }
    printf("\n");
}