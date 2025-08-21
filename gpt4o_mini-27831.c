//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

// Function to convert RGB to Hexadecimal
void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hexadecimal to RGB
void hexToRgb(const char *hex, int *r, int *g, int *b) {
    sscanf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to display menu options
void displayMenu() {
    printf("Color Code Converter\n");
    printf("=====================\n");
    printf("1. RGB to Hexadecimal\n");
    printf("2. Hexadecimal to RGB\n");
    printf("3. Exit\n");
    printf("Select an option: ");
}

// Function to handle RGB to Hex conversion
void handleRgbToHex() {
    int r, g, b;
    char hex[8];

    printf("Enter R, G, B values (0-255) separated by spaces: ");
    scanf("%d %d %d", &r, &g, &b);
    
    // Validate the input values
    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        printf("Error: RGB values must be between 0 and 255.\n");
        return;
    }

    rgbToHex(r, g, b, hex);
    printf("Hexadecimal Color Code: %s\n", hex);
}

// Function to handle Hex to RGB conversion
void handleHexToRgb() {
    char hex[8];
    int r, g, b;

    printf("Enter Hexadecimal color code (e.g., #FF5733): ");
    scanf("%s", hex);
    
    // Validate the input format
    if (hex[0] != '#' || strlen(hex) != 7) {
        printf("Error: Invalid hexadecimal format. Please use #RRGGBB format.\n");
        return;
    }

    hexToRgb(hex, &r, &g, &b);
    printf("RGB Values: R: %d G: %d B: %d\n", r, g, b);
}

int main() {
    int choice;

    while (1) {
        displayMenu();

        // Get user choice
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                handleRgbToHex();
                break;
            case 2:
                handleHexToRgb();
                break;
            case 3:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please select 1, 2, or 3.\n");
        }
        
        printf("\n"); // For better formatting in output
    }

    return 0;
}