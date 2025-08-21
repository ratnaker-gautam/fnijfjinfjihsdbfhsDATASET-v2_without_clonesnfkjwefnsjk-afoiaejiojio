//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert RGB to Hexadecimal format
void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hexadecimal to RGB format
void hexToRgb(const char *hex, int *r, int *g, int *b) {
    if (sscanf(hex + 1, "%2X%2X%2X", r, g, b) != 3) {
        fprintf(stderr, "Invalid hex color format. Please use #RRGGBB.\n");
        exit(EXIT_FAILURE);
    }
}

// Function to display the menu options
void displayMenu() {
    printf("\nColor Code Converter\n");
    printf("1. RGB to HEX\n");
    printf("2. HEX to RGB\n");
    printf("3. Exit\n");
    printf("Choose an option (1-3): ");
}

// Function to read RGB values from user
void getRgbValues(int *r, int *g, int *b) {
    printf("Enter Red value (0-255): ");
    scanf("%d", r);
    printf("Enter Green value (0-255): ");
    scanf("%d", g);
    printf("Enter Blue value (0-255): ");
    scanf("%d", b);
}

// Function to read Hex value from user
void getHexValue(char *hex) {
    printf("Enter Hex color code (e.g., #RRGGBB): ");
    scanf("%s", hex);
}

int main() {
    int choice;
    do {
        displayMenu();
        scanf("%d", &choice);
        
        if (choice == 1) {
            // RGB to HEX conversion
            int r, g, b;
            char hex[8];

            getRgbValues(&r, &g, &b);

            // Check for valid range
            if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
                fprintf(stderr, "RGB values must be between 0 and 255.\n");
                continue;
            }

            rgbToHex(r, g, b, hex);
            printf("Hexadecimal color code: %s\n", hex);
        } 
        else if (choice == 2) {
            // HEX to RGB conversion
            char hex[8];
            int r, g, b;

            getHexValue(hex);

            // Remove # if present
            if (hex[0] == '#') {
                hex[0] = '\0';
                strcpy(hex, hex + 1);
            }

            hexToRgb(hex, &r, &g, &b);
            printf("RGB values: R=%d, G=%d, B=%d\n", r, g, b);
        } 
        else if (choice != 3) {
            printf("Invalid choice. Please try again.\n");
        }
        
    } while (choice != 3);
    
    printf("Thank you for using the Color Code Converter! Goodbye.\n");
    return 0;
}